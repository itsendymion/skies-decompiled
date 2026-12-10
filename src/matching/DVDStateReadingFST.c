typedef signed int s32;
typedef unsigned int u32;

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCommandCallback)(s32 result, DVDCommandBlock *block);

struct DVDCommandBlock {
    DVDCommandBlock *next;
    DVDCommandBlock *previous;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void *address;
    u32 currentTransferSize;
    u32 transferredSize;
    void *id;
    DVDCommandCallback callback;
    void *userData;
};

typedef struct DVDBB2 {
    u32 bootFilePosition;
    u32 fstPosition;
    u32 fstLength;
} DVDBB2;

typedef struct OSBootInfo {
    unsigned char pad_00[0x38];
    void *fstLocation;
    u32 fstMaxLength;
} OSBootInfo;

extern DVDBB2 BB2_803180A0;
extern OSBootInfo *bootInfo_80347A08;
extern DVDCommandBlock *executing_80347A00;
extern DVDCommandBlock DummyCommandBlock_803180E0;
extern void (*lbl_80347A44)(void);
extern s32 lbl_80347A34;
__declspec(section ".sdata") extern const char lbl_803468BC[];
extern char lbl_802FAAFC[];

extern void boot_report_fatal_error(const char *file, s32 line, const char *format, ...);
extern void fn_80239BDC(void *address, u32 length, u32 offset,
                        void (*callback)(u32 interruptType));
extern void fn_8023AF80(void);
extern void fn_8023AFB4(void);
extern void __DVDFSInit(void);
extern void stateReady_8023BD48(void);

void fn_8023AE48(u32 interruptType);

void fn_8023ADB4(void)
{
    lbl_80347A44 = fn_8023ADB4;

    if (bootInfo_80347A08->fstMaxLength < BB2_803180A0.fstLength) {
        boot_report_fatal_error(lbl_803468BC, 630, lbl_802FAAFC);
    }

    fn_80239BDC(bootInfo_80347A08->fstLocation,
                (BB2_803180A0.fstLength + 31) & ~31,
                BB2_803180A0.fstPosition, fn_8023AE48);
}

void fn_8023AE48(u32 interruptType)
{
    DVDCommandBlock *finished;

    if (interruptType == 16) {
        executing_80347A00->state = -1;
        fn_8023AF80();
        return;
    }

    if (interruptType & 1) {
        lbl_80347A34 = 0;
        __DVDFSInit();
        finished = executing_80347A00;
        executing_80347A00 = &DummyCommandBlock_803180E0;
        finished->state = 0;
        if (finished->callback != 0) {
            finished->callback(0, finished);
        }
        stateReady_8023BD48();
    } else {
        fn_8023AFB4();
    }
}
