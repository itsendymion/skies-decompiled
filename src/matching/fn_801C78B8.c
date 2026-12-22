typedef unsigned long size_t;
typedef unsigned int u32;

extern u32 pad_inputs[];

extern void *memset(void *dest, int value, size_t count);

/*
 * Resets the four 0x24-byte input rows at pad_inputs and sets word +0x14
 * of each row to 6.
 */
void pad_rows_reset(void) {
    memset(pad_inputs, 0, 0x90);
    pad_inputs[5] = 6;
    pad_inputs[14] = 6;
    pad_inputs[23] = 6;
    pad_inputs[32] = 6;
}
