typedef unsigned char u8;
typedef unsigned int u32;

extern u8 gTRKState[];

u32 TRKTargetStopped(void) {
    u8 *state = gTRKState;
    return *(u32 *)(state + 0x98);
}
