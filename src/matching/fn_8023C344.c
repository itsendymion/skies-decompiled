/* Dolphin DVD busy-state interrupt callback. */
typedef signed int s32;
typedef unsigned int u32;
typedef int BOOL;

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

volatile u32 __DIRegs[] : 0xCC006000;

static char BB2[0x40];
static DVDCommandBlock DummyCommandBlock;
extern DVDCommandBlock *executing_80347A00;
extern volatile u32 CurrCommand_80347A1C;
extern volatile u32 lbl_80347A20;
extern DVDCommandCallback lbl_80347A24;
extern volatile u32 ResumeFromHere_80347A28;
extern volatile s32 lbl_80347A34;
extern s32 ResetRequired_80347A38;
extern s32 lbl_80347A14;

static u32 DmaCommand[1] = {0xFFFFFFFF};
static u32 ImmCommand[3] = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF};

extern void __DVDStoreErrorCode(u32 error);
extern void DVDReset(void);
extern void cbForStateError_8023AED4(u32 interruptType);
extern void DVDLowStopMotor(void (*callback)(u32 interruptType));
extern void stateReady_8023BD48(void);
extern void cbForStateMotorStopped_8023BC64(u32 interruptType);
extern void DVDLowWaitCoverClose(void (*callback)(u32 interruptType));
extern void stateBusy_8023C024(DVDCommandBlock *block);
extern void fn_8023A18C(u32 subcommand, u32 length, u32 offset,
                       void (*callback)(u32 interruptType));
extern void fn_8023B090(u32 interruptType);
extern void fn_8023A064(void (*callback)(u32 interruptType));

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
        executing_80347A00 = &DummyCommandBlock;
        finished->state = 10;
        if (finished->callback) {
            finished->callback(-3, finished);
        }
        if (lbl_80347A24) {
            lbl_80347A24(0, finished);
        }
        stateReady_8023BD48();
        return 1;
    }
    return 0;
}

static inline BOOL IsDmaCommand(u32 command)
{
    if (command == 1 || command == 4 || command == 5 || command == 14) {
        return 1;
    }
    if (command == DmaCommand[0]) {
        return 1;
    }
    return 0;
}

static inline BOOL IsImmCommandWithResult(u32 command)
{
    u32 i;

    if (command == 9 || command == 10 || command == 11 || command == 12) {
        return 1;
    }
    for (i = 0; i < 3; i++) {
        if (command == ImmCommand[i]) {
            return 1;
        }
    }
    return 0;
}

void fn_8023C344(u32 interruptType)
{
    DVDCommandBlock *finished;
    s32 result;

    if (interruptType == 16) {
        executing_80347A00->state = -1;
        stateTimeout();
        return;
    }

    if (CurrCommand_80347A1C == 3 || CurrCommand_80347A1C == 15) {
        if (interruptType & 2) {
            executing_80347A00->state = -1;
            stateError(0x1234567);
            return;
        }
        lbl_80347A34 = 0;
        if (CurrCommand_80347A1C == 15) {
            ResetRequired_80347A38 = 1;
        }
        if (!CheckCancel(7)) {
            executing_80347A00->state = 7;
            DVDLowWaitCoverClose(cbForStateMotorStopped_8023BC64);
        }
        return;
    }

    if (IsDmaCommand(CurrCommand_80347A1C)) {
        executing_80347A00->transferredSize +=
            executing_80347A00->currentTransferSize - __DIRegs[6];
    }
    if (interruptType & 8) {
        lbl_80347A20 = 0;
        finished = executing_80347A00;
        executing_80347A00 = &DummyCommandBlock;
        finished->state = 10;
        if (finished->callback) {
            finished->callback(-3, finished);
        }
        if (lbl_80347A24) {
            lbl_80347A24(0, finished);
        }
        stateReady_8023BD48();
        return;
    }
    if (interruptType & 1) {
        lbl_80347A34 = 0;
        if (CheckCancel(0)) {
            return;
        }

        if (IsDmaCommand(CurrCommand_80347A1C)) {
            if (executing_80347A00->transferredSize !=
                executing_80347A00->length) {
                stateBusy_8023C024(executing_80347A00);
                return;
            }
            finished = executing_80347A00;
            executing_80347A00 = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback(finished->transferredSize, finished);
            }
            stateReady_8023BD48();
            return;
        } else if (IsImmCommandWithResult(CurrCommand_80347A1C)) {
            if (CurrCommand_80347A1C == 11 || CurrCommand_80347A1C == 10) {
                result = __DIRegs[8] * 4;
            } else {
                result = __DIRegs[8];
            }
            finished = executing_80347A00;
            executing_80347A00 = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback(result, finished);
            }
            stateReady_8023BD48();
            return;
        } else if (CurrCommand_80347A1C == 6) {
            if (executing_80347A00->currentTransferSize == 0) {
                if (__DIRegs[8] & 1) {
                    finished = executing_80347A00;
                    executing_80347A00 = &DummyCommandBlock;
                    finished->state = 9;
                    if (finished->callback) {
                        finished->callback(-2, finished);
                    }
                    stateReady_8023BD48();
                    return;
                }
                lbl_80347A14 = 0;
                executing_80347A00->currentTransferSize = 1;
                fn_8023A18C(0, executing_80347A00->length,
                            executing_80347A00->offset, fn_8023C344);
                return;
            }
            finished = executing_80347A00;
            executing_80347A00 = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback(0, finished);
            }
            stateReady_8023BD48();
            return;
        } else {
            finished = executing_80347A00;
            executing_80347A00 = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback(0, finished);
            }
            stateReady_8023BD48();
            return;
        }
    }

    if (CurrCommand_80347A1C == 14) {
        executing_80347A00->state = -1;
        stateError(0x1234567);
        return;
    }
    if ((CurrCommand_80347A1C == 1 || CurrCommand_80347A1C == 4 ||
         CurrCommand_80347A1C == 5 || CurrCommand_80347A1C == 14) &&
        executing_80347A00->transferredSize == executing_80347A00->length) {
        if (CheckCancel(0)) {
            return;
        }
        finished = executing_80347A00;
        executing_80347A00 = &DummyCommandBlock;
        finished->state = 0;
        if (finished->callback) {
            finished->callback(finished->transferredSize, finished);
        }
        stateReady_8023BD48();
        return;
    }
    fn_8023A064(fn_8023B090);
}
