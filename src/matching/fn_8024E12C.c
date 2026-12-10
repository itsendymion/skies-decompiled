typedef unsigned int u32;
typedef unsigned short u16;
typedef int s32;

extern volatile u16 *__peReg;

void fn_8024E12C(s32 mode, u32 src_factor, u32 dst_factor, u32 logic_op) {
    volatile u16 *base = __peReg;
    volatile u16 *reg = base + 1;
    u32 value = base[1];
    u32 blend = (mode == 1) || (mode == 3);
    u32 subtract = mode == 3;
    u32 logic = mode == 2;
    u32 with_blend = (value & ~1u) | blend;
    u32 with_subtract = (with_blend & ~0x800u) | (subtract << 11);
    u32 with_logic = (with_subtract & ~2u) | (logic << 1);
    u32 with_logic_op = (with_logic & ~0xf000u) | (logic_op << 12);
    u32 with_src = (with_logic_op & ~0x700u) | (src_factor << 8);
    u32 with_dst = (with_src & ~0xe0u) | (dst_factor << 5);

    with_dst &= 0x00ffffffu;
    with_dst |= 0x41000000u;
    *reg = with_dst;
}
