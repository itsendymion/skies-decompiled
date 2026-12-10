typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct DVDCommandBlock {
    char _00[0xC];
    int state;
    char _10[0x18];
    void (*callback)(int result, struct DVDCommandBlock* block);
} DVDCommandBlock;

typedef struct OSAlarm OSAlarm;

extern char BB2_803180A0[];
extern DVDCommandBlock* executing_80347A00;
extern int CurrCommand_80347A1C;

extern void __DVDClearWaitingQueue(void);
extern void stateReady_8023BD48(void);
extern void DVDReset(void);
extern void OSCreateAlarm(OSAlarm* alarm);
extern void OSSetAlarm(OSAlarm* alarm, u64 tick, void (*handler)(OSAlarm*, void*));
extern void AlarmHandler_8023BA8C(OSAlarm* alarm, void* context);

void cbForStateMotorStopped_8023BC64(u32 intType) {
    DVDCommandBlock* block;
    char* bb2 = BB2_803180A0;

    *(volatile u32*)0xCC006004 = 0;
    executing_80347A00->state = 3;

    switch (CurrCommand_80347A1C) {
    case 4:
    case 5:
    case 13:
    case 15:
        __DVDClearWaitingQueue();
        block = executing_80347A00;
        executing_80347A00 = (DVDCommandBlock*)(bb2 + 0x40);
        if (block->callback != 0) {
            block->callback(-4, block);
        }
        stateReady_8023BD48();
        break;
    default:
        DVDReset();
        OSCreateAlarm((OSAlarm*)(bb2 + 0x70));
        OSSetAlarm(
            (OSAlarm*)(bb2 + 0x70),
            (u64)((*(volatile u32*)0x800000F8 / 4 / 1000) * 1150),
            AlarmHandler_8023BA8C);
        break;
    }
}
