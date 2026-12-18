/* Scratch space the browser runtime uses to pause the program while it waits
   for keyboard input (Binaryen Asyncify). main.cpp itself is compiled unchanged. */
static unsigned char buf[64 * 1024] __attribute__((aligned(16)));
__attribute__((export_name("asyncify_buffer"))) void *asyncify_buffer(void) { return buf; }
__attribute__((export_name("asyncify_buffer_size"))) unsigned asyncify_buffer_size(void) { return sizeof buf; }
