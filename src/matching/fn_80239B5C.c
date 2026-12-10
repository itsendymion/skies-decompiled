typedef signed int s32;
typedef unsigned int u32;

typedef void (*DVDLowCallback)(u32 cause);

typedef struct DVDCommand {
    s32 cmd;
    void *addr;
    u32 length;
    u32 offset;
    DVDLowCallback callback;
} DVDCommand;

extern DVDCommand CommandList_80317FD0[3];
extern u32 WorkAroundSeekLocation_803479C0;
extern volatile s32 NextCommandNumber_803479DC;
extern int fn_80239E74(u32 offset, DVDLowCallback callback);

void fn_80239B5C(void *addr, u32 length, u32 offset,
                 DVDLowCallback callback)
{
    DVDCommand *commands = CommandList_80317FD0;
    u32 alignedOffset = offset & ~0x7FFF;
    u32 newOffset;

    if (alignedOffset == 0) {
        newOffset = 0;
    } else {
        newOffset = alignedOffset + WorkAroundSeekLocation_803479C0;
    }

    commands[0].cmd = 2;
    commands[0].offset = newOffset;
    commands[0].callback = callback;
    commands[1].cmd = 1;
    commands[1].addr = addr;
    commands[1].length = length;
    commands[1].offset = offset;
    commands[1].callback = callback;
    commands[2].cmd = -1;
    NextCommandNumber_803479DC = 0;
    fn_80239E74(newOffset, callback);
}
