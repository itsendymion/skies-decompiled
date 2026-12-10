typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

s16 bit_array_set_clear_test(s16 bit, u32 *bits, s16 mode)
{
    s16 word;
    s16 position;
    u32 mask;

    word = bit / 32;
    position = bit % 32;
    mask = 1 << position;
    switch (mode) {
    case 0:
        bits[word] |= mask;
        break;
    case 1:
        bits[word] &= ~(1 << position);
        break;
    case 2:
        return (bits[word] & mask) != 0;
    }
    return 1;
}
