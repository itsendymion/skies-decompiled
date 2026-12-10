typedef signed int s32;

/*
 * Maps a packed-stream record kind to its element stride in words.
 * Kinds 0x00 and 0xFF return 0x80000000 (header-only record; 0xFF ends
 * the stream); unknown kinds return 0.
 */
s32 ninja_vertex_stride_words(s32 arg0) {
    if (arg0 == 0x29) {
        goto ret6;
    }

    if (arg0 >= 0x29) {
        goto high;
    }

    if (arg0 == 0x22) {
        goto ret3;
    }

    if (arg0 >= 0x22) {
        goto ret4_low;
    }

    if (arg0 == 0) {
        goto ret_min;
    }

    goto ret0;

high:
    if (arg0 >= 0x33) {
        goto high2;
    }

    if (arg0 == 0x30) {
        goto ret4_high;
    }

    if (arg0 >= 0x30) {
        goto ret5;
    }

    goto ret7;

high2:
    if (arg0 == 0xff) {
        goto ret_min;
    }

    goto ret0;

ret3:
    return 3;
ret4_low:
    return 4;
ret6:
    return 6;
ret7:
    return 7;
ret4_high:
    return 4;
ret5:
    return 5;
/* Negative: callers advance by (step & 0xFFFF) = 0 words. */
ret_min:
    return (s32)0x80000000;
ret0:
    return 0;
}
