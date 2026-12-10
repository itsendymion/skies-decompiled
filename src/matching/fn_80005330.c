typedef unsigned char u8;
typedef unsigned int u32;

extern u32 lbl_8031AFD0;
extern u8 gTRKCPUState[];
extern u32 lbl_802FBDE0[];
extern u8 gTRKInterruptVectorTable[];

extern void *fn_800033D8(void *destination, const void *source, u32 length);
extern void fn_80257AF8(void *address, u32 length);

inline u32 translate_address(u32 address)
{
    u32 base = lbl_8031AFD0;

    if (address >= base && address < base + 0x4000) {
        if ((*(u32 *)(gTRKCPUState + 0x238) & 3) != 0) {
            return address;
        }
    }

    return (address & 0x3FFFFFFF) | 0x80000000;
}

inline void copy_vector(u32 offset)
{
    u32 destination = translate_address(offset);

    fn_800033D8((void *)destination, gTRKInterruptVectorTable + offset, 0x100);
    fn_80257AF8((void *)destination, 0x100);
}

inline void copy_vectors(void)
{
    int i;
    u32 mask;

    mask = *(u32 *)translate_address(0x44);

    for (i = 0; i <= 14; i++) {
        if ((mask & (1 << i)) != 0) {
            copy_vector(lbl_802FBDE0[i]);
        }
    }
}

__declspec(section ".init") void fn_80005330(void)
{
    copy_vectors();
}
