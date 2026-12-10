typedef unsigned int u32;
typedef signed int s32;

typedef struct DVDCommandBlock {
    struct DVDCommandBlock *next;
    struct DVDCommandBlock *previous;
    u32 command;
    s32 state;
} DVDCommandBlock;

extern DVDCommandBlock *executing_80347A00;
extern DVDCommandBlock DummyCommandBlock_803180E0;
extern int PausingFlag_80347A10;
extern int FatalErrorFlag_80347A18;
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

static inline s32 blockStatus(DVDCommandBlock *block) {
    u32 enabled = OSDisableInterrupts();
    s32 status = block->state;
    if (status == 3) {
        status = 1;
    }
    OSRestoreInterrupts(enabled);
    return status;
}

int DVDGetDriveStatus(void) {
    DVDCommandBlock *block;
    s32 status;
    u32 enabled = OSDisableInterrupts();
    if (FatalErrorFlag_80347A18 != 0) {
        status = -1;
    } else if (PausingFlag_80347A10 != 0) {
        status = 8;
    } else if ((block = executing_80347A00) == 0) {
        status = 0;
    } else if (block == &DummyCommandBlock_803180E0) {
        status = 0;
    } else {
        status = blockStatus(block);
    }
    OSRestoreInterrupts(enabled);
    return status;
}
