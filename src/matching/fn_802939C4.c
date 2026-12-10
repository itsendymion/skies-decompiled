typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

/* Keyframe track helpers: records are stride bytes apart and start with a u32 frame time. */
static inline u32 *KeyAt(u8 *keys, s32 stride, u32 index)
{
    return (u32 *)(keys + index * stride);
}

/* Binary search for the last record whose time is <= key (index 0 when key precedes all). */
static inline u32 FindKey(u8 *keys, s32 stride, u32 count, u32 key)
{
    u32 low;
    u32 high;
    u32 mid;

    high = count;
    low = 0;
    while (high - low > 1) {
        mid = (low + high) >> 1;
        if (key >= *KeyAt(keys, stride, mid)) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return low;
}

/* Bracket time in a u32-keyed track: returns both records and the fraction between them. */
void motion_find_keys_32bit(u8 *keys, u32 stride, u32 count, u32 **lower_out, u32 **upper_out, f32 *fraction, f32 time)
{
    u32 low;
    u32 *lower;
    u32 *upper;
    s32 span;

    low = FindKey(keys, stride, count, time);
    lower = KeyAt(keys, stride, low);
    if (low < count - 1) {
        upper = KeyAt(keys, stride, low + 1);
    } else {
        upper = (u32 *)keys;
    }
    *lower_out = lower;
    *upper_out = upper;
    span = *upper - *lower;
    if (span > 0) {
        *fraction = (time - (f32)*lower) / (f32)span;
    } else {
        *fraction = time - (f32)*lower;
    }
}
