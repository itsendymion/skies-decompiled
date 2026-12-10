typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct OSBootInfo {
    u8 pad_00[0x20];
    u32 magic;
} OSBootInfo;

typedef struct OSThreadQueue {
    void *head;
    void *tail;
} OSThreadQueue;

extern s32 DVDInitialized_80347A40;
extern char *__DVDVersion;
extern OSBootInfo *bootInfo_80347A08;
extern void *IDShouldBe_80347A04;
extern OSThreadQueue __DVDThreadQueue;
extern s32 FirstTimeInBootrom_80347A3C;
extern char JtagMessage_802FAAF0[] : 0x802FAAF0;
extern volatile u32 DIRegs_CC006000[] : 0xCC006000;

extern void OSRegisterVersion(char *version);
extern void __DVDFSInit(void);
extern void __DVDClearWaitingQueue(void);
extern void __DVDInitWA(void);
extern void *__OSSetInterruptHandler(u32 interrupt, void *handler);
extern void __DVDInterruptHandler(void);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void OSInitThreadQueue(void *queue);
extern void OSReport(char *format, ...);
extern void __fstLoad(void);

void DVDInit(void)
{
    u32 *diskID;

    if (DVDInitialized_80347A40 == 0) {
        OSRegisterVersion(__DVDVersion);
        DVDInitialized_80347A40 = 1;
        __DVDFSInit();
        __DVDClearWaitingQueue();
        __DVDInitWA();

        bootInfo_80347A08 = (OSBootInfo *)0x80000000;
        IDShouldBe_80347A04 = (void *)0x80000000;
        __OSSetInterruptHandler(0x15, __DVDInterruptHandler);
        __OSUnmaskInterrupts(0x400);
        OSInitThreadQueue(&__DVDThreadQueue);

        DIRegs_CC006000[0] = 0x2A;
        DIRegs_CC006000[1] = 0;

        diskID = (u32 *)((u8 *)bootInfo_80347A08 + 0x20);
        if (*diskID == 0xE5207C22) {
            OSReport(JtagMessage_802FAAF0);
            __fstLoad();
        } else if (*diskID != 0x0D15EA5E) {
            FirstTimeInBootrom_80347A3C = 1;
        }
    }
}
