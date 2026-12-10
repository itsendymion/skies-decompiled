typedef signed int s32;
typedef unsigned int u32;
typedef int BOOL;

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCommandCallback)(s32 result, DVDCommandBlock *block);
typedef void (*DVDStateFunction)(DVDCommandBlock *block);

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

extern DVDCommandBlock *executing_80347A00;
extern DVDCommandBlock DummyCommandBlock_803180E0;
extern DVDBB2 BB2_803180A0;
extern OSBootInfo *bootInfo_80347A08;
extern volatile u32 lbl_80347A20;
extern DVDCommandCallback lbl_80347A24;
extern volatile u32 ResumeFromHere_80347A28;
extern volatile s32 lbl_80347A34;
extern DVDStateFunction lbl_80347A44;
__declspec(section ".sdata") extern const char lbl_803468BC[];
extern char lbl_802FAAFC[];

extern void __DVDStoreErrorCode(u32 error);
extern void DVDReset(void);
extern void DVDLowStopMotor(void (*callback)(u32 interruptType));
extern void cbForStateError_8023AED4(u32 interruptType);
extern void boot_report_fatal_error(const char *file, s32 line, const char *format, ...);
extern void fn_80239BDC(void *address, u32 length, u32 offset,
                        void (*callback)(u32 interruptType));
extern void fn_8023A064(void (*callback)(u32 interruptType));
extern void fn_8023ADB4(void);
extern void fn_8023AE48(u32 interruptType);
extern void fn_8023B090(u32 interruptType);
extern void fn_8023BC3C(void);
extern void stateBusy_8023C024(DVDCommandBlock *block);
extern void stateReady_8023BD48(void);

static inline void stateTimeout(void)
{
    __DVDStoreErrorCode(0x1234568);
    DVDReset();
    cbForStateError_8023AED4(0);
}

static inline void stateError(u32 error)
{
    __DVDStoreErrorCode(error);
    DVDLowStopMotor(cbForStateError_8023AED4);
}

static inline BOOL CheckCancel(u32 resume)
{
    DVDCommandBlock *finished;

    if (lbl_80347A20) {
        ResumeFromHere_80347A28 = resume;
        lbl_80347A20 = 0;
        finished = executing_80347A00;
        executing_80347A00 = &DummyCommandBlock_803180E0;
        finished->state = 10;
        if (finished->callback != 0) {
            finished->callback(-3, finished);
        }
        if (lbl_80347A24 != 0) {
            lbl_80347A24(0, finished);
        }
        stateReady_8023BD48();
        return 1;
    }
    return 0;
}

static inline void stateReadingFST(void)
{
    lbl_80347A44 = (DVDStateFunction)fn_8023ADB4;

    if (bootInfo_80347A08->fstMaxLength < BB2_803180A0.fstLength) {
        boot_report_fatal_error(lbl_803468BC, 630, lbl_802FAAFC);
    }

    fn_80239BDC(bootInfo_80347A08->fstLocation,
                (BB2_803180A0.fstLength + 31) & ~31,
                BB2_803180A0.fstPosition, fn_8023AE48);
}

void fn_8023B798(u32 interruptType)
{
    if (interruptType == 16) {
        executing_80347A00->state = -1;
        stateTimeout();
        return;
    }

    if (interruptType & 2) {
        executing_80347A00->state = -1;
        stateError(0x1234567);
        return;
    }

    lbl_80347A34 = 0;
    if (!CheckCancel(1)) {
        executing_80347A00->state = 6;
        fn_8023BC3C();
    }
}

void fn_8023B8AC(u32 interruptType)
{
    if (interruptType == 16) {
        executing_80347A00->state = -1;
        stateTimeout();
        return;
    }

    if (interruptType & 1) {
        lbl_80347A34 = 0;
        stateReadingFST();
    } else {
        fn_8023A064(fn_8023B090);
    }
}

void fn_8023B990(u32 interruptType)
{
    if (interruptType == 16) {
        executing_80347A00->state = -1;
        stateTimeout();
        return;
    }

    if (interruptType & 1) {
        lbl_80347A34 = 0;
        if (!CheckCancel(0)) {
            executing_80347A00->state = 1;
            stateBusy_8023C024(executing_80347A00);
        }
    } else {
        fn_8023A064(fn_8023B090);
    }
}
