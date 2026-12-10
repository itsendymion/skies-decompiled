typedef unsigned int u32;

typedef struct ChannelRegs {
    u32 control;
    u32 pad[4];
} ChannelRegs;

u32 fn_80263C48(int channel, int enable2, int enable8, int enable800) {
    volatile ChannelRegs *reg = (volatile ChannelRegs *)0xCC006800;
    u32 old;
    u32 value;

    reg += channel;
    value = reg->control;
    old = value;
    value &= 0x7F5U;

    if (enable2 != 0) {
        value |= 0x2;
    }
    if (enable8 != 0) {
        value |= 0x8;
    }
    if (enable800 != 0) {
        value |= 0x800;
    }
    reg->control = value;
    return old;
}
