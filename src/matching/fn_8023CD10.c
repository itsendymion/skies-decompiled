typedef unsigned int u32;
typedef signed int s32;

typedef struct DVDCommandBlock {
    unsigned char pad_00[0xC];
    s32 state_0C;
} DVDCommandBlock;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

s32 fn_8023CD10(DVDCommandBlock *block) {
    u32 enabled = OSDisableInterrupts();
    s32 current = block->state_0C;
    s32 result;

    if (current == 3) {
        result = 1;
    } else {
        result = current;
    }

    OSRestoreInterrupts(enabled);
    return result;
}
