/* Whole-function asm: MetroTRK TRKOpenFile-style host
   file-I/O service stub — an unconditional trap into the debugger (twui). */
asm void fn_80259488(void) {
    twi 31, r0, 0
}
