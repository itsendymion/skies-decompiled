typedef unsigned long size_t;
typedef unsigned int u32;

extern u32 lbl_8030A6D4[];

extern void *memset(void *dest, int value, size_t count);

/*
 * Resets the four 0x24-byte input rows at lbl_8030A6D4 and sets word +0x14
 * of each row to 6.
 */
void pad_rows_reset(void) {
    memset(lbl_8030A6D4, 0, 0x90);
    lbl_8030A6D4[5] = 6;
    lbl_8030A6D4[14] = 6;
    lbl_8030A6D4[23] = 6;
    lbl_8030A6D4[32] = 6;
}
