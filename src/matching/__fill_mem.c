typedef unsigned char u8;
typedef unsigned int u32;

__declspec(section ".init") void __fill_mem(void *destination, int value, u32 length) {
    u8 *byte_destination;
    u32 *word_destination;
    u32 count;
    u32 fill;

    fill = (u8)value;
    byte_destination = (u8 *)destination - 1;

    if (length >= 32) {
        count = ~(u32)byte_destination & 3;

        if (count != 0) {
            length -= count;

            do {
                *++byte_destination = (u8)fill;
            } while (--count);
        }

        if (fill != 0) {
            fill = (fill << 24) | (fill << 16) | (fill << 8) | fill;
        }

        word_destination = (u32 *)(byte_destination - 3);
        count = length >> 5;

        if (count != 0) {
            do {
                word_destination[1] = fill;
                word_destination[2] = fill;
                word_destination[3] = fill;
                word_destination[4] = fill;
                word_destination[5] = fill;
                word_destination[6] = fill;
                word_destination[7] = fill;
                *(word_destination += 8) = fill;
            } while (--count);
        }

        count = (length >> 2) & 7;

        if (count != 0) {
            do {
                *++word_destination = fill;
            } while (--count);
        }

        byte_destination = (u8 *)word_destination + 3;
        length &= 3;
    }

    if (length != 0) {
        do {
            *++byte_destination = (u8)fill;
        } while (--length);
    }
}
