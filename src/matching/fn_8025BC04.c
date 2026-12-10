int fn_8025BC04(unsigned int value)
{
    int trailing_zeros;
    int bits_remaining;
    int half_width;
    int shift;
    unsigned int mask;

    bits_remaining = 32;
    mask = 0xFFFF;
    half_width = 16;
    trailing_zeros = 0;
    shift = 16;

    while (bits_remaining != 0) {
        if ((value & mask) == 0) {
            trailing_zeros += shift;
            value >>= shift;
            bits_remaining -= shift;
        } else if (mask == 1) {
            break;
        }

        if (half_width > 1) {
            half_width /= 2;
        }
        if (mask > 1) {
            mask >>= half_width;
            shift -= half_width;
        }
    }

    return trailing_zeros;
}
