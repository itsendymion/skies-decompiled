typedef unsigned char u8;
typedef unsigned int u32;

int fn_8025EF48(const u8 *left, const u8 *right, u32 count) {
    const u8 *left_iter = left - 1;
    const u8 *right_iter = right - 1;

    count++;
    while (--count != 0) {
        u32 left_byte = *++left_iter;
        u32 right_byte = *++right_iter;

        if (left_byte != right_byte) {
            return left_byte - right_byte;
        }
        if (left_byte == 0) {
            break;
        }
    }

    return 0;
}
