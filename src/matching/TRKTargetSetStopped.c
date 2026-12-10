typedef unsigned char u8;
typedef unsigned int u32;

extern u8 gTRKState[];

void TRKTargetSetStopped(u32 stopped) {
    u8 *state = gTRKState;
    *(u32 *)(state + 0x98) = stopped;
}
