typedef signed int s32;
typedef unsigned int u32;
typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock *block);

struct DVDCommandBlock {
    DVDCommandBlock *next;
    DVDCommandBlock *previous;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void *addr;
    u32 curr_transfer_size;
    u32 transferred_size;
    void *id;
    DVDCBCallback callback;
    void *user_data;
};

typedef struct DVDDriveInfo8023CBFC { char data[0x20]; } DVDDriveInfo8023CBFC;
extern s32 autoInvalidation_803468B4;
extern DVDCommandBlock *executing_80347A00;
extern s32 PauseFlag_80347A0C;
extern void DCInvalidateRange(void *addr, u32 size);
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern s32 __DVDPushWaitingQueue(s32 priority, DVDCommandBlock *block);
extern void stateReady(void);

static inline s32 issueCommand8023CBFC(s32 priority, DVDCommandBlock *block)
{
    u32 enabled;
    s32 result;
    if (autoInvalidation_803468B4 != 0 &&
        (block->command == 1 || block->command == 4 || block->command == 5 || block->command == 14)) {
        DCInvalidateRange(block->addr, block->length);
    }
    enabled = OSDisableInterrupts();
    block->state = 2;
    result = __DVDPushWaitingQueue(priority, block);
    if (executing_80347A00 == 0 && PauseFlag_80347A0C == 0) {
        stateReady();
    }
    OSRestoreInterrupts(enabled);
    return result;
}

s32 DVDInquiryAsync(DVDCommandBlock *block, DVDDriveInfo8023CBFC *info, DVDCBCallback callback)
{
    s32 idle;
    block->command = 14;
    block->addr = info;
    block->length = 0x20;
    block->transferred_size = 0;
    block->callback = callback;
    idle = issueCommand8023CBFC(2, block);
    return idle;
}
