typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TRKEvent {
    u8 data[12];
} TRKEvent;

extern u8 gTRKState[];
extern u8 gTRKCPUState[];

extern void fn_80253468(TRKEvent *event, u8 type);
extern void fn_80253480(TRKEvent *event);
extern int fn_8025920C(u32 *out, u32 address, u32 *size, int unused, int flag);

void TRKPostInterruptEvent(void) {
    TRKEvent event;
    u32 instruction;
    u32 size;
    u8 eventType;
    int exceptionID;

    if (*(int *)(gTRKState + 0x9C) != 0) {
        *(int *)(gTRKState + 0x9C) = 0;
        return;
    }

    exceptionID = *(u32 *)(gTRKCPUState + 0x2F8) & 0xFFFF;
    switch (exceptionID) {
    case 0x700:
    case 0xD00:
        size = 4;
        fn_8025920C(&instruction, *(u32 *)(gTRKCPUState + 0x80), &size, 0, 1);
        if (instruction == 0x0FE00000) {
            eventType = 5;
        } else {
            eventType = 3;
        }
        break;
    default:
        eventType = 4;
        break;
    }

    fn_80253468(&event, eventType);
    fn_80253480(&event);
}
