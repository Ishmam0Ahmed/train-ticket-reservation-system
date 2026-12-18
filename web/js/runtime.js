// Runs the unmodified main.cpp, compiled to WebAssembly (WASI), in the browser.
//
// The C++ program reads with `cin`, which expects to block until the user types a
// line. A web page cannot block, so the .wasm file is post-processed with Binaryen's
// Asyncify pass: when the program asks for input and none is waiting, the runtime
// pauses it, waits for the next line, then resumes it exactly where it stopped.

const ESUCCESS = 0;
const EBADF = 8;
const ENOSYS = 52;

export class ProgramExit extends Error {
  constructor(code) {
    super(`Program exited with code ${code}`);
    this.code = code;
  }
}

export class ConsoleProgram {
  /**
   * @param {WebAssembly.Module} module compiled train.wasm
   * @param {object} io
   * @param {(text: string) => void} io.write   receives stdout/stderr text
   * @param {() => Promise<string>} io.readLine resolves with the next line the user typed
   */
  constructor(module, io) {
    this.module = module;
    this.io = io;
    this.pending = []; // bytes typed but not yet read by the program
    this.decoder = new TextDecoder();
    this.encoder = new TextEncoder();
  }

  async run() {
    const instance = await WebAssembly.instantiate(this.module, {
      wasi_snapshot_preview1: this.wasiImports(),
    });
    const ex = instance.exports;
    this.ex = ex;
    this.memory = ex.memory;

    // Asyncify keeps the paused call stack in a buffer reserved inside the program.
    const buf = ex.asyncify_buffer();
    const size = ex.asyncify_buffer_size();
    this.dataAddr = buf;
    const view = new Int32Array(this.memory.buffer, buf, 2);
    view[0] = buf + 8;
    view[1] = buf + size;

    try {
      ex._start();
      while (ex.asyncify_get_state() === 1) {
        // The program is waiting for a line of input.
        ex.asyncify_stop_unwind();
        const line = await this.io.readLine();
        this.pending.push(...this.encoder.encode(line + "\n"));
        ex.asyncify_start_rewind(this.dataAddr);
        ex._start();
      }
      return 0;
    } catch (err) {
      if (err instanceof ProgramExit) return err.code;
      throw err;
    }
  }

  view() {
    return new DataView(this.memory.buffer);
  }

  wasiImports() {
    const self = this;
    return {
      fd_write(fd, iovs, iovsLen, nwrittenPtr) {
        if (fd !== 1 && fd !== 2) return EBADF;
        const v = self.view();
        let total = 0;
        let text = "";
        for (let i = 0; i < iovsLen; i++) {
          const ptr = v.getUint32(iovs + i * 8, true);
          const len = v.getUint32(iovs + i * 8 + 4, true);
          text += self.decoder.decode(new Uint8Array(self.memory.buffer, ptr, len), { stream: true });
          total += len;
        }
        if (text) self.io.write(text);
        v.setUint32(nwrittenPtr, total, true);
        return ESUCCESS;
      },

      fd_read(fd, iovs, iovsLen, nreadPtr) {
        if (fd !== 0) return EBADF;
        const ex = self.ex;
        if (ex.asyncify_get_state() === 2) {
          // Resuming after a pause: the line the user typed is now in `pending`.
          ex.asyncify_stop_rewind();
        } else if (self.pending.length === 0) {
          // Nothing typed yet: pause the program until a line arrives.
          ex.asyncify_start_unwind(self.dataAddr);
          return 0;
        }
        const v = self.view();
        let total = 0;
        for (let i = 0; i < iovsLen && self.pending.length; i++) {
          const ptr = v.getUint32(iovs + i * 8, true);
          const len = v.getUint32(iovs + i * 8 + 4, true);
          const n = Math.min(len, self.pending.length);
          new Uint8Array(self.memory.buffer, ptr, n).set(self.pending.splice(0, n));
          total += n;
        }
        v.setUint32(nreadPtr, total, true);
        return ESUCCESS;
      },

      fd_fdstat_get(fd, statPtr) {
        if (fd > 2) return EBADF;
        const v = self.view();
        v.setUint8(statPtr, 2); // character device
        v.setUint16(statPtr + 2, 0, true);
        v.setBigUint64(statPtr + 8, 0n, true);
        v.setBigUint64(statPtr + 16, 0n, true);
        return ESUCCESS;
      },
      fd_close: () => ESUCCESS,
      fd_seek: () => ENOSYS,
      fd_prestat_get: () => EBADF,
      fd_prestat_dir_name: () => EBADF,
      environ_sizes_get(countPtr, sizePtr) {
        const v = self.view();
        v.setUint32(countPtr, 0, true);
        v.setUint32(sizePtr, 0, true);
        return ESUCCESS;
      },
      environ_get: () => ESUCCESS,
      proc_exit(code) {
        throw new ProgramExit(code);
      },
    };
  }
}
