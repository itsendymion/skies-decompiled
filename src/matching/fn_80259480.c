/* Whole-function asm: MetroTRK TRKAccessFile-style host
   file-I/O service stub — an unconditional trap into the debugger (twui). */
asm void fn_80259480(void) {
    twi 31, r0, 0
}
