import { ConsoleProgram } from "./runtime.js";

const out = document.getElementById("out");
const screen = document.getElementById("screen");
const form = document.getElementById("prompt");
const input = document.getElementById("line");
const statusEl = document.getElementById("status");
const restartBtn = document.getElementById("restart");

// The original program spins forever if a number prompt gets letters (cin enters a
// fail state). Stop it after this much output with no input in between.
const RUNAWAY_LIMIT = 50_000;

let modulePromise = null;
let session = 0;
let waiting = null;
const history = [];
let historyPos = 0;

// Output is collected while the program runs and drawn once it pauses for input,
// so a burst of printing never makes the page redraw thousands of times.
let buffered = "";
function flush() {
  if (buffered) { const t = buffered; buffered = ""; append(t); }
}

function append(text, cls) {
  if (cls) {
    const span = document.createElement("span");
    span.className = cls;
    span.textContent = text;
    out.appendChild(span);
  } else {
    const last = out.lastChild;
    if (last && last.nodeType === Node.TEXT_NODE) last.appendData(text);
    else out.appendChild(document.createTextNode(text));
  }
  screen.scrollTop = screen.scrollHeight;
}

class Runaway extends Error {}

async function start() {
  const id = ++session;
  out.textContent = "";
  buffered = "";
  waiting = null;
  input.value = "";
  input.disabled = true;
  statusEl.textContent = "Loading…";

  modulePromise ??= WebAssembly.compileStreaming
    ? WebAssembly.compileStreaming(fetch("web/train.wasm"))
    : fetch("web/train.wasm").then(r => r.arrayBuffer()).then(b => WebAssembly.compile(b));

  let module;
  try {
    module = await modulePromise;
  } catch (err) {
    modulePromise = null;
    statusEl.textContent = "Could not load";
    append("The program could not be loaded. Check your connection and press Restart.\n", "sys");
    return;
  }

  let sinceInput = 0;
  const program = new ConsoleProgram(module, {
    write(text) {
      if (id !== session) throw new Runaway();
      sinceInput += text.length;
      if (sinceInput > RUNAWAY_LIMIT) throw new Runaway();
      buffered += text;
    },
    readLine() {
      if (id !== session) return new Promise(() => {});
      sinceInput = 0;
      flush();
      statusEl.textContent = "Waiting for your input";
      input.disabled = false;
      input.focus({ preventScroll: true });
      screen.scrollTop = screen.scrollHeight;
      return new Promise(resolve => { waiting = resolve; });
    },
  });

  statusEl.textContent = "Running";
  try {
    const code = await program.run();
    if (id !== session) return;
    flush();
    input.disabled = true;
    statusEl.textContent = `Exited with code ${code}`;
    append("\n[Program finished. Press Restart to run it again.]\n", "sys");
  } catch (err) {
    if (id !== session) return;
    if (buffered.length > 4000) buffered = "…" + buffered.slice(-4000);
    flush();
    input.disabled = true;
    if (err instanceof Runaway) {
      statusEl.textContent = "Stopped";
      append("\n[Stopped: the program was stuck in a loop. This happens in the original too when a menu that expects a number gets letters. Press Restart.]\n", "sys");
    } else {
      statusEl.textContent = "Crashed";
      append(`\n[The program stopped unexpectedly: ${err.message}. Press Restart.]\n`, "sys");
      console.error(err);
    }
  }
}

form.addEventListener("submit", e => {
  e.preventDefault();
  if (!waiting) return;
  const line = input.value;
  input.value = "";
  input.disabled = true;
  append(line + "\n", "typed");
  if (line.trim()) { history.push(line); }
  historyPos = history.length;
  statusEl.textContent = "Running";
  const resolve = waiting;
  waiting = null;
  resolve(line);
});

input.addEventListener("keydown", e => {
  if (e.key === "ArrowUp" && historyPos > 0) {
    input.value = history[--historyPos];
    e.preventDefault();
  } else if (e.key === "ArrowDown" && historyPos < history.length) {
    historyPos++;
    input.value = history[historyPos] ?? "";
    e.preventDefault();
  }
});

screen.addEventListener("click", () => {
  if (!input.disabled && !window.getSelection().toString()) input.focus({ preventScroll: true });
});

restartBtn.addEventListener("click", start);

start();
