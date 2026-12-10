typedef unsigned int u32;

extern char OSCacheStrings_802F9680[];

extern u32 PPCMfl2cr(void);
extern void PPCMtl2cr(u32 value);
extern int DBPrintf(const char* format, ...);
extern void __sync(void);

void L2GlobalInvalidate(void)
{
    __sync();
    PPCMtl2cr(PPCMfl2cr() & ~0x80000000);
    __sync();

    PPCMtl2cr(PPCMfl2cr() | 0x00200000);
    while (PPCMfl2cr() & 1) {
    }

    PPCMtl2cr(PPCMfl2cr() & ~0x00200000);
    while (PPCMfl2cr() & 1) {
        DBPrintf(OSCacheStrings_802F9680);
    }
}
