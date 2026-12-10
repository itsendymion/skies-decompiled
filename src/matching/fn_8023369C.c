/* Retail stack-frame query used by the game diagnostic backtrace.
 * This hand-written leaf must return its caller's r1 without allocating a frame. */
asm void *fn_8023369C(void)
{
    nofralloc
    mr r3, r1
    blr
}
