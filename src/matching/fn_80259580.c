typedef unsigned char u8;
typedef unsigned int u32;

extern u32 lbl_8031AFD0;
extern u8 gTRKCPUState[];

u32 fn_80259580(u32 addr) {
    u32 base = lbl_8031AFD0;

    if (addr >= base && addr < base + 0x4000) {
        if ((*(u32 *)(gTRKCPUState + 0x238) & 3) != 0) {
            return addr;
        }
    }

    return (addr & 0x3FFFFFFF) | 0x80000000;
}
