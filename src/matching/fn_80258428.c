typedef unsigned char u8;
typedef unsigned int u32;

extern u8 gTRKCPUState[];

u32 fn_80258428(void) {
    u8 *state = gTRKCPUState;
    return *(u32 *)(state + 0x80);
}
