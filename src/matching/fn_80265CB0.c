typedef unsigned int u32;

void fn_80265CB0(u32 channel, u32 value) {
    u32 offset = channel * 12;
    volatile u32 *registers = (volatile u32 *)0xCC006400;

    *(volatile u32 *)((u32)registers + offset) = value;
}
