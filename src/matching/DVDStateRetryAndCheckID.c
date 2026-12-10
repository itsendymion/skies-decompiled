typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef int BOOL;

typedef struct DVDDiskID {
    char gameName[4];
    char company[2];
    u8 diskNumber;
    u8 gameVersion;
    u8 streaming;
    u8 streamingBufferSize;
    u8 padding[22];
} DVDDiskID;

typedef struct DVDBB2 {
    u32 bootFilePosition;
    u32 fstPosition;
    u32 fstLength;
    u32 fstMaxLength;
    void *fstAddress;
    u32 userPosition;
    u32 userLength;
    u32 padding;
} DVDBB2;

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
    DVDDiskID *id;
    DVDCommandCallback callback;
    void *userData;
};

#pragma align 32
static DVDBB2 BB2_803180A0;
static DVDDiskID lbl_803180C0;
#pragma align reset
extern DVDCommandBlock *executing_80347A00;
extern DVDCommandBlock DummyCommandBlock_803180E0;
extern DVDDiskID *IDShouldBe_80347A04;
extern volatile u32 CurrCommand_80347A1C;
extern volatile u32 lbl_80347A20;
extern DVDCommandCallback lbl_80347A24;
extern volatile u32 ResumeFromHere_80347A28;
extern volatile s32 lbl_80347A34;
extern BOOL ResetRequired_80347A38;
extern DVDStateFunction lbl_80347A44;

extern void __DVDStoreErrorCode(u32 error);
extern void DVDReset(void);
extern void DVDLowStopMotor(void (*callback)(u32 interruptType));
extern void cbForStateError_8023AED4(u32 interruptType);
extern void fn_8023AF80(void);
extern void fn_8023BC3C(void);
extern void stateReady_8023BD48(void);
extern BOOL fn_8023D6F0(DVDDiskID *left, DVDDiskID *right);
extern s32 fn_8025C6C4(const void *left, const void *right, u32 length);
extern void *memcpy(void *destination, const void *source, u32 length);
extern void DCInvalidateRange(void *address, u32 length);
extern void fn_8023B684(DVDCommandBlock *block);
extern void fn_8023B6B8(DVDCommandBlock *block);
extern void fn_8023B798(u32 interruptType);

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

void fn_8023B44C(u32 interruptType)
{
    if (interruptType == 16) {
        executing_80347A00->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError_8023AED4(0);
        return;
    }

    if (interruptType & 2) {
        executing_80347A00->state = -1;
        stateError(0x1234567);
        return;
    }

    lbl_80347A34 = 0;
    if (CurrCommand_80347A1C == 4 || CurrCommand_80347A1C == 5
        || CurrCommand_80347A1C == 13 || CurrCommand_80347A1C == 15) {
        ResetRequired_80347A38 = 1;
    }

    if (!CheckCancel(2)) {
        executing_80347A00->state = 11;
        fn_8023BC3C();
    }
}

void fn_8023B5A4(void)
{
    switch (CurrCommand_80347A1C) {
    case 3:
        if (fn_8023D6F0(&lbl_803180C0, executing_80347A00->id)) {
            memcpy(IDShouldBe_80347A04, &lbl_803180C0, sizeof(DVDDiskID));
            executing_80347A00->state = 1;
            DCInvalidateRange(&BB2_803180A0, sizeof(DVDBB2));
            lbl_80347A44 = (DVDStateFunction)fn_8023B6B8;
            fn_8023B6B8(executing_80347A00);
        } else {
            DVDLowStopMotor(fn_8023B798);
        }
        break;
    default:
        if (fn_8025C6C4(&lbl_803180C0, IDShouldBe_80347A04,
                        sizeof(DVDDiskID))
            != 0) {
            DVDLowStopMotor(fn_8023B798);
        } else {
            lbl_80347A44 = (DVDStateFunction)fn_8023B684;
            fn_8023B684(executing_80347A00);
        }
        break;
    }
}
