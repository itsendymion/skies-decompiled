typedef unsigned int u32;

extern char OSCacheStrings_802F9680[];

extern u32 PPCMfhid0(void);
extern u32 PPCMfl2cr(void);
extern u32 PPCMfmsr(void);
extern void PPCMtmsr(u32 value);
extern void PPCMtl2cr(u32 value);
extern void ICEnable(void);
extern void DCEnable(void);
extern void L2GlobalInvalidate(void);
extern void DMAErrorHandler(int error, void* context, ...);
extern void* OSSetErrorHandler(int error, void* handler);
extern int DBPrintf(const char* format, ...);
extern void __sync(void);

void __OSCacheInit(void)
{
    char* strings = OSCacheStrings_802F9680;

    if (!(PPCMfhid0() & 0x00008000)) {
        ICEnable();
        DBPrintf(strings + 0x1AC);
    }
    if (!(PPCMfhid0() & 0x00004000)) {
        DCEnable();
        DBPrintf(strings + 0x1C8);
    }

    if (!(PPCMfl2cr() & 0x80000000)) {
        u32 oldMSR = PPCMfmsr();
        __sync();
        PPCMtmsr(0x30);
        __sync();
        __sync();
        PPCMtl2cr(PPCMfl2cr() & ~0x80000000);
        __sync();
        L2GlobalInvalidate();
        PPCMtmsr(oldMSR);
        PPCMtl2cr((PPCMfl2cr() | 0x80000000) & ~0x00200000);
        DBPrintf(strings + 0x1E4);
    }

    OSSetErrorHandler(1, DMAErrorHandler);
    DBPrintf(strings + 0x1FC);
}
