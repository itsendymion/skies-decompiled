typedef signed char s8;
typedef unsigned int u32;

/* Sets bits 0x1/0x2/0x4/0x8/0x10 of *arg0 when the matching flag argument
 * is exactly 1 and clears them otherwise; higher bits are preserved.
 */
void menu_record_set_five_flags(u32 *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5) {
    if (arg1 == 1) {
        arg0[0] |= 0x1;
    } else {
        arg0[0] &= ~0x1;
    }
    if (arg2 == 1) {
        arg0[0] |= 0x2;
    } else {
        arg0[0] &= ~0x2;
    }
    if (arg3 == 1) {
        arg0[0] |= 0x4;
    } else {
        arg0[0] &= ~0x4;
    }
    if (arg4 == 1) {
        arg0[0] |= 0x8;
    } else {
        arg0[0] &= ~0x8;
    }
    if (arg5 == 1) {
        arg0[0] |= 0x10;
    } else {
        arg0[0] &= ~0x10;
    }
}
