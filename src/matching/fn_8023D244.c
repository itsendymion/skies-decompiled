typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock *block);

struct DVDCommandBlock {
    u8 pad_00[0x28];
    DVDCBCallback callback;
};

extern DVDCommandBlock *executing_80347A00;
extern volatile u32 PauseFlag_80347A0C;
extern volatile s32 PausingFlag_80347A10;
extern volatile u32 Canceling_80347A20;
extern DVDCBCallback CancelCallback_80347A24;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void __DVDClearWaitingQueue(void);
extern DVDCommandBlock *__DVDPopWaitingQueue(void);
extern int fn_8023CE18(DVDCommandBlock *block, DVDCBCallback callback);
extern void stateReady_8023BD48(void);

static inline void DVDPause(void)
{
    u32 level = OSDisableInterrupts();

    PauseFlag_80347A0C = 1;
    if (executing_80347A00 == 0) {
        PausingFlag_80347A10 = 1;
    }
    OSRestoreInterrupts(level);
}

static inline void DVDResume(void)
{
    u32 level = OSDisableInterrupts();

    PauseFlag_80347A0C = 0;
    if (PausingFlag_80347A10 != 0) {
        PausingFlag_80347A10 = 0;
        stateReady_8023BD48();
    }
    OSRestoreInterrupts(level);
}

static inline int DVDCancelAllAsync(DVDCBCallback callback)
{
    DVDCommandBlock *block;
    int result;
    u32 enabled = OSDisableInterrupts();

    DVDPause();
    while ((block = __DVDPopWaitingQueue()) != 0) {
        fn_8023CE18(block, 0);
    }

    if (executing_80347A00 != 0) {
        result = fn_8023CE18(executing_80347A00, callback);
    } else {
        result = 1;
        if (callback != 0) {
            callback(0, 0);
        }
    }
    DVDResume();
    OSRestoreInterrupts(enabled);
    return result;
}

void fn_8023D244(DVDCBCallback callback)
{
    u32 enabled = OSDisableInterrupts();

    __DVDClearWaitingQueue();
    if (Canceling_80347A20) {
        CancelCallback_80347A24 = callback;
    } else {
        if (executing_80347A00 != 0) {
            executing_80347A00->callback = 0;
        }
        DVDCancelAllAsync(callback);
    }
    OSRestoreInterrupts(enabled);
}
