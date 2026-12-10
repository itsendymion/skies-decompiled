typedef signed int s32;
typedef unsigned int u32;
typedef unsigned long long OSTime;

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCallback)(s32 result, DVDCommandBlock *block);

struct DVDCommandBlock {
    DVDCommandBlock *next;
    DVDCommandBlock *previous;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void *address;
    u32 current_transfer_size;
    u32 transferred_size;
    void *disk_id;
    DVDCallback callback;
};

extern u32 __OSBusClock : 0x800000F8;
extern unsigned char BB2_803180A0[];
__declspec(section ".sdata") extern DVDCommandBlock *executing_80347A00;
__declspec(section ".sdata") extern s32 CurrCommand_80347A1C;

void __DVDClearWaitingQueue(void);
void stateReady_8023BD48(void);
void DVDReset(void);
void OSCreateAlarm(void *alarm);
void OSSetAlarm(void *alarm, OSTime ticks, void (*handler)(void));
void AlarmHandler_8023BA8C(void);

#define OS_TIMER_CLOCK (__OSBusClock / 4)
#define OSMillisecondsToTicks(milliseconds) \
    ((milliseconds) * (OS_TIMER_CLOCK / 1000))

void fn_8023BAD0(void)
{
    DVDCommandBlock *finished;
    unsigned char *bb2 = BB2_803180A0;

    switch (CurrCommand_80347A1C) {
    case 4:
    case 5:
    case 13:
    case 15:
        __DVDClearWaitingQueue();
        finished = executing_80347A00;
        executing_80347A00 = (DVDCommandBlock *)(bb2 + 0x40);
        if (finished->callback) {
            finished->callback(-4, finished);
        }
        stateReady_8023BD48();
        break;

    default:
        DVDReset();
        OSCreateAlarm(bb2 + 0x70);
        OSSetAlarm(bb2 + 0x70, OSMillisecondsToTicks(1150),
                   AlarmHandler_8023BA8C);
        break;
    }
}
