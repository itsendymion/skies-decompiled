typedef unsigned char u8;
typedef unsigned int u32;

extern u8 gTRKState[];

int fn_802581AC(void) {
    *(u32 *)(gTRKState + 0x98) = 1;
    return 0;
}
