typedef unsigned int u32;

/* Returns 1 when arg0 is non-null, arg0[0] != 0 and arg0[1] > 1 (unsigned);
   0 otherwise. */
int record_present_and_above_one(u32 *arg0) {
    u32 value;
    u32 one;

    if (arg0 == 0) {
        return 0;
    }
    if (arg0[0] == 0) {
        return 0;
    }

    value = arg0[1];
    one = 1;
    /* Gekko slw yields 0 for the shift by 32 when value == 1, so this is
       value > 1u (the C shift by 32 is undefined behaviour). */
    return (u32)(value << __cntlzw(value ^ one)) >> 31;
}
