/* Binary search over u16-keyed records (stride bytes apart) for the pair bracketing time;
   returns both records and the fraction between them. */
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long size_t;
typedef float f32;

void motion_find_keys_16bit(u8 *keys, u32 stride, u32 count, u16 **lower_out, u16 **upper_out, f32 *fraction, f32 time)
{
    size_t mid;
    size_t high;
    size_t low;
    u16 *lower;
    u16 *upper;
    s16 span;

    high = count;
    low = 0;
    while (high - low > 1) {
        mid = (low + high) >> 1;
        if ((u16)time >= *(u16 *)(keys + mid * stride)) {
            low = mid;
        } else {
            high = mid;
        }
    }
    lower = (u16 *)(keys + low * stride);
    upper = (u16 *)keys;
    if (low < (size_t)count - 1) {
        upper = (u16 *)(keys + (low + 1) * stride);
    }
    *lower_out = lower;
    *upper_out = upper;
    span = (s16)*upper - (s16)*lower;
    if (span > 0) {
        *fraction = (time - (f32)*lower) / (f32)span;
    } else {
        *fraction = time - (f32)*lower;
    }
}
