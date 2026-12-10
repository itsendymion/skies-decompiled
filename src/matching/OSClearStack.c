typedef unsigned char u8;
typedef unsigned int u32;

typedef struct OSThread {
    u8 pad_000[0x308];
    void *stackEnd;
} OSThread;

extern OSThread *CurrentThread_800000E4 : 0x800000E4;
extern void *fn_8023369C(void);

void OSClearStack(u8 value)
{
    u32 fill;
    u32 *stackPointer;
    u32 *clearStart;

    fill = ((u32)value << 24) | ((u32)value << 16) |
           ((u32)value << 8) | value;
    stackPointer = (u32 *)fn_8023369C();
    clearStart = (u32 *)((u8 *)CurrentThread_800000E4->stackEnd + 4);
    while (clearStart < stackPointer) {
        *clearStart++ = fill;
    }
}
