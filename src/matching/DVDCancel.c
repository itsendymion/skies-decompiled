typedef signed int s32;
typedef unsigned int u32;

typedef struct DVDCommandBlock {
    struct DVDCommandBlock *next;
    struct DVDCommandBlock *previous;
    volatile u32 command;
    volatile s32 state;
} DVDCommandBlock;

typedef void (*DVDCallback)(s32 result, DVDCommandBlock *block);

__declspec(section ".sdata") extern u32 __DVDThreadQueue;

s32 fn_8023CE18(DVDCommandBlock *block, DVDCallback callback);
void fn_8023D134(s32 result, DVDCommandBlock *block);
u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);
void fn_80238268(void *queue);

s32 fn_8023D088(DVDCommandBlock *block)
{
    u32 enabled;
    s32 state;
    u32 command;

    if (!fn_8023CE18(block, fn_8023D134)) {
        return -1;
    }

    enabled = OSDisableInterrupts();
    for (;;) {
        state = block->state;
        if (state == 0 || state == -1 || state == 10) {
            break;
        }

        if (state == 3) {
            command = block->command;
            if (command == 4 || command == 5 ||
                command == 13 || command == 15) {
                break;
            }
        }

        fn_80238268(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return 0;
}
