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

extern DVDCommandBlock *executing_80347A00;
extern DVDCommandBlock DummyCommandBlock_803180E0;
extern volatile u32 lbl_80347A20;
extern DVDCommandCallback lbl_80347A24;
extern volatile u32 ResumeFromHere_80347A28;
extern DVDStateFunction lbl_80347A44;
volatile u32 DVD_DI_REGISTERS[] : 0xCC006000;

extern void __DVDStoreErrorCode(u32 error);
extern void DVDReset(void);
extern void DVDLowStopMotor(void (*callback)(u32 interruptType));
extern void fn_80239E74(u32 offset, void (*callback)(u32 interruptType));
extern void fn_8023A064(void (*callback)(u32 interruptType));
extern u32 fn_8023AFDC(u32 error);
extern void cbForStateError_8023AED4(u32 interruptType);
extern void fn_8023AF80(void);
extern void fn_8023B424(void);
extern void fn_8023BAD0(void);
extern void fn_8023BC3C(void);
extern void stateReady_8023BD48(void);

void fn_8023B324(u32 interruptType);
void fn_8023B38C(u32 interruptType);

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

void fn_8023B090(u32 interruptType)
{
    u32 error;
    u32 status;
    u32 errorCategory;
    u32 resume;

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

    error = DVD_DI_REGISTERS[8];
    status = error & 0xFF000000;
    errorCategory = fn_8023AFDC(error);

    if (errorCategory == 1) {
        executing_80347A00->state = -1;
        stateError(error);
        return;
    }

    if (errorCategory == 2 || errorCategory == 3) {
        resume = 0;
    } else if (status == 0x01000000) {
        resume = 4;
    } else if (status == 0x02000000) {
        resume = 6;
    } else if (status == 0x03000000) {
        resume = 3;
    } else {
        resume = 5;
    }

    if (CheckCancel(resume)) {
        return;
    }

    if (errorCategory == 2) {
        __DVDStoreErrorCode(error);
        fn_8023B424();
        return;
    }

    if (errorCategory == 3) {
        if ((error & 0x00FFFFFF) == 0x00031100) {
            fn_80239E74(executing_80347A00->offset, fn_8023B324);
        } else {
            lbl_80347A44(executing_80347A00);
        }
        return;
    }

    if (status == 0x01000000) {
        executing_80347A00->state = 5;
        fn_8023BC3C();
    } else if (status == 0x02000000) {
        executing_80347A00->state = 3;
        fn_8023BAD0();
    } else if (status == 0x03000000) {
        executing_80347A00->state = 4;
        fn_8023BC3C();
    } else {
        executing_80347A00->state = -1;
        stateError(0x1234567);
    }
}

void fn_8023B324(u32 interruptType)
{
    if (interruptType == 16) {
        executing_80347A00->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError_8023AED4(0);
        return;
    }

    if (interruptType & 1) {
        fn_8023B424();
        return;
    }

    fn_8023A064(fn_8023B38C);
}

void fn_8023B38C(u32 interruptType)
{
    if (interruptType == 16) {
        executing_80347A00->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError_8023AED4(0);
        return;
    }

    executing_80347A00->state = -1;
    if (interruptType & 2) {
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError_8023AED4);
        return;
    }

    __DVDStoreErrorCode(DVD_DI_REGISTERS[8]);
    DVDLowStopMotor(cbForStateError_8023AED4);
}
