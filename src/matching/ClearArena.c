typedef unsigned char u8;
typedef unsigned int u32;

extern u32 BOOT_REGION_START : (0x812FDFF0);
extern u32 BOOT_REGION_END : (0x812FDFEC);
extern void *__OSSavedRegionStart;
extern void *__OSSavedRegionEnd;

u32 OSGetResetCode(void);
void *OSGetArenaHi(void);
void *OSGetArenaLo(void);
void *memset(void *dest, int value, u32 size);

void ClearArena_80231AF8(void)
{
    if (OSGetResetCode() != 0x80000000) {
        __OSSavedRegionStart = 0;
        __OSSavedRegionEnd = 0;
        memset(OSGetArenaLo(), 0U, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        return;
    }

    __OSSavedRegionStart = (void *)BOOT_REGION_START;
    __OSSavedRegionEnd = (void *)BOOT_REGION_END;
    if (*(u32 *)&BOOT_REGION_START == 0U) {
        memset(OSGetArenaLo(), 0U, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        return;
    }

    if ((u32)OSGetArenaLo() < *(u32 *)&__OSSavedRegionStart) {
        if ((u32)OSGetArenaHi() <= *(u32 *)&__OSSavedRegionStart) {
            memset(OSGetArenaLo(), 0U,
                   (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
            return;
        }

        memset(OSGetArenaLo(), 0U,
               *(u32 *)&__OSSavedRegionStart - (u32)OSGetArenaLo());

        if ((u32)OSGetArenaHi() > *(u32 *)&__OSSavedRegionEnd) {
            memset(__OSSavedRegionEnd, 0,
                   (u8 *)OSGetArenaHi() - (u8 *)__OSSavedRegionEnd);
        }
    }
}
