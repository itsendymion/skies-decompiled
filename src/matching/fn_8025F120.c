typedef unsigned int u32;

char *fn_8025F120(char *dst, const char *src) {
    unsigned char *dst_cursor = (unsigned char *)dst;
    const unsigned char *src_cursor = (const unsigned char *)src;
    unsigned int src_align;

    if (((unsigned int)dst_cursor & 3) == (src_align = (unsigned int)src_cursor & 3)) {
        if (src_align != 0) {
            unsigned char value = *src_cursor;

            *dst_cursor = value;
            if (value == '\0') {
                return dst;
            }

            {
                unsigned int count = 3 - src_align;

                while (count != 0) {
                    value = *++src_cursor;
                    *++dst_cursor = value;
                    if (value == '\0') {
                        return dst;
                    }
                    count--;
                }
            }

            dst_cursor++;
            src_cursor++;
        }

        {
            u32 word = *(const u32 *)src_cursor;
            u32 mask = 0x80808080;

            if (((word - 0x01010101) & mask) == 0) {
                dst_cursor -= 4;

                do {
                    *(u32 *)(dst_cursor += 4) = word;
                    word = *(const u32 *)(src_cursor += 4);
                } while (((word - 0x01010101) & mask) == 0);

                dst_cursor += 4;
            }
        }
    }

    {
        unsigned char value = *src_cursor;

        *dst_cursor = value;
        if (value == '\0') {
            return dst;
        }

        do {
            value = *++src_cursor;
            *++dst_cursor = value;
        } while (value != '\0');
    }

    return dst;
}
