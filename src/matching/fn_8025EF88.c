typedef unsigned char u8;
typedef unsigned int u32;

int fn_8025EF88(const u8 *left, const u8 *right) {
    u32 right_align;
    u32 left_align;
    u8 left_raw = *left;
    u8 right_raw = *right;
    u32 left_byte = left_raw;
    u32 right_byte = right_raw;
    int diff = left_byte - right_byte;

    if (diff != 0) {
        return diff;
    }

    right_align = (u32)right & 3;
    if (right_align == (left_align = (u32)left & 3)) {
        if (left_align != 0) {
            u32 count;

            if (left_byte == 0) {
                return 0;
            }

            count = 3 - left_align;

            while (count != 0) {
                left_raw = *++left;
                right_raw = *++right;
                left_byte = left_raw;
                right_byte = right_raw;
                diff = left_byte - right_byte;
                if (diff != 0) {
                    return diff;
                }
                if (left_byte == 0) {
                    return 0;
                }
                count--;
            }

            left++;
            right++;
        }

        {
            u32 left_word = *(const u32 *)left;
            u32 mask = 0x80808080;
            u32 right_word = *(const u32 *)right;

            if (((left_word - 0x01010101) & mask) == 0) {
                goto compare_word;
                do {
                    left_word = *(const u32 *)(left += 4);
                    right_word = *(const u32 *)(right += 4);
                    if (((left_word - 0x01010101) & mask) != 0) {
                        break;
                    }
compare_word:
                    if (left_word != right_word) {
                        if (left_word > right_word) {
                            return 1;
                        }
                        return -1;
                    }
                } while (1);
            }
        }

        left_raw = *left;
        right_raw = *right;
        left_byte = left_raw;
        right_byte = right_raw;
        diff = left_byte - right_byte;
        if (diff != 0) {
            return diff;
        }
    }

    if (left_byte == 0) {
        return 0;
    }

    do {
        left_raw = *++left;
        right_raw = *++right;
        left_byte = left_raw;
        right_byte = right_raw;
        diff = left_byte - right_byte;
        if (diff != 0) {
            return diff;
        }
    } while (left_byte != 0);

    return 0;
}
