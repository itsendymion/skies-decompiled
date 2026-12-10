typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct DVDCommandBlock {
    char _00[8];
    int command;
    int state;
    char _10[0x18];
    void (*callback)(int result, struct DVDCommandBlock* block);
} DVDCommandBlock;

typedef struct OSAlarm OSAlarm;

extern char BB2_803180A0[];
extern DVDCommandBlock* executing_80347A00;
extern int PauseFlag_80347A0C;
extern int PausingFlag_80347A10;
extern int FatalErrorFlag_80347A18;
extern volatile u32 CurrCommand_80347A1C;
extern volatile u32 ResumeFromHere_80347A28;
extern int CancelLastError_80347A2C;

extern int __DVDCheckWaitingQueue(void);
extern DVDCommandBlock* __DVDPopWaitingQueue(void);
extern void __DVDClearWaitingQueue(void);
extern void __DVDStoreErrorCode(int code);
extern void DVDReset(void);
extern void DVDLowWaitCoverClose(void (*callback)(u32));
extern void DVDLowStopMotor(void (*callback)(u32));
extern void cbForStateMotorStopped_8023BC64(u32 intType);
extern void cbForStateError_8023AED4(u32 intType);
extern void OSCreateAlarm(OSAlarm* alarm);
extern void OSSetAlarm(OSAlarm* alarm, u64 tick, void (*handler)(OSAlarm*, void*));
extern void AlarmHandler_8023BA8C(OSAlarm* alarm, void* context);
extern void stateBusy_8023C024(DVDCommandBlock* block);
void stateReady_8023BD48(void);

static inline void stateMotorStopped(char* bb2) {
    DVDCommandBlock* finished;

    switch (CurrCommand_80347A1C) {
    case 4:
    case 5:
    case 13:
    case 15:
        __DVDClearWaitingQueue();
        finished = executing_80347A00;
        executing_80347A00 = (DVDCommandBlock*)(bb2 + 0x40);
        if (finished->callback != 0) {
            finished->callback(-4, finished);
        }
        stateReady_8023BD48();
        break;
    default:
        DVDReset();
        OSCreateAlarm((OSAlarm*)(bb2 + 0x70));
        OSSetAlarm((OSAlarm*)(bb2 + 0x70),
                   (u64)((*(volatile u32*)0x800000F8 / 4 / 1000) * 1150),
                   AlarmHandler_8023BA8C);
        break;
    }
}

void stateReady_8023BD48(void) {
    char* bb2 = BB2_803180A0;

    if (__DVDCheckWaitingQueue() == 0) {
        executing_80347A00 = 0;
        return;
    }
    if (PauseFlag_80347A0C != 0) {
        PausingFlag_80347A10 = 1;
        executing_80347A00 = 0;
        return;
    }
    executing_80347A00 = __DVDPopWaitingQueue();
    if (FatalErrorFlag_80347A18) {
        DVDCommandBlock* finished;

        executing_80347A00->state = -1;
        finished = executing_80347A00;
        executing_80347A00 = (DVDCommandBlock*)(bb2 + 0x40);
        if (finished->callback) {
            finished->callback(-1, finished);
        }
        stateReady_8023BD48();
        return;
    }

    CurrCommand_80347A1C = executing_80347A00->command;
    if (ResumeFromHere_80347A28 != 0) {
        switch (ResumeFromHere_80347A28) {
        case 1:
            executing_80347A00->state = 1;
            stateMotorStopped(bb2);
            break;
        case 2:
            executing_80347A00->state = 11;
            DVDLowWaitCoverClose(cbForStateMotorStopped_8023BC64);
            break;
        case 3:
            executing_80347A00->state = 4;
            DVDLowWaitCoverClose(cbForStateMotorStopped_8023BC64);
            break;
        case 4:
            executing_80347A00->state = 5;
            DVDLowWaitCoverClose(cbForStateMotorStopped_8023BC64);
            break;
        case 6:
        case 7:
            executing_80347A00->state = 3;
            stateMotorStopped(bb2);
            break;
        case 5:
            executing_80347A00->state = -1;
            __DVDStoreErrorCode(CancelLastError_80347A2C);
            DVDLowStopMotor(cbForStateError_8023AED4);
            break;
        }
        ResumeFromHere_80347A28 = 0;
        return;
    }
    executing_80347A00->state = 1;
    stateBusy_8023C024(executing_80347A00);
}
