typedef unsigned int u32;

u32 fn_80245BC8(u32 value) {
    u32 high_bit = value >> 31;
    u32 result;
    u32 bit;
    u32 low_shift_adjust;
    u32 high_shift;

    low_shift_adjust = 0;
    high_shift = 1;
    result = 0;
    bit = 0;

    while (bit < 32) {
        if (bit > 15) {
            if (bit == 31) {
                result |= high_bit;
            } else {
                result |= (value & (1U << bit)) >> high_shift;
                high_shift += 2;
            }
        } else {
            result |= (value & (1U << bit)) << (31 - bit - low_shift_adjust);
            low_shift_adjust++;
        }
        bit++;
    }

    return result;
}
