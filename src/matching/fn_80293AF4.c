typedef unsigned int u32;
typedef unsigned char u8;

u32 motion_search_last_key(u32 *base, u32 stride, u32 high, u32 key) {
    u32 low = 0;

    while (high - low > 1) {
        u32 mid = (low + high) >> 1;
        u32 value = *(u32 *)((u8 *)base + mid * stride);

        if (key >= value) {
            low = mid;
        } else {
            high = mid;
        }
    }

    return low;
}
