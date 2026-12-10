typedef unsigned short u16;
typedef unsigned int u32;

extern volatile u16 *__cpReg;

#define GX_GET_CP_REG(offset) \
    (*(volatile u16 *)((volatile u16 *)__cpReg + (offset)))

static inline u32 read_stable_counter(
    u32 low_register,
    u32 high_register
) {
    u32 first_high;
    u32 second_high;
    u32 low;

    first_high = GX_GET_CP_REG(high_register);
    do {
        second_high = first_high;
        low = GX_GET_CP_REG(low_register);
        first_high = GX_GET_CP_REG(high_register);
    } while (first_high != second_high);

    return (first_high << 16) | low;
}

#pragma scheduling off
void fn_80252D88(
    u32 *transform_wait_input,
    u32 *transform_wait_output,
    u32 *rasterizer_busy,
    u32 *clock_count
) {
    *rasterizer_busy = read_stable_counter(32, 33);
    *clock_count = read_stable_counter(34, 35);
    *transform_wait_input = read_stable_counter(36, 37);
    *transform_wait_output = read_stable_counter(38, 39);
}
#pragma scheduling reset
