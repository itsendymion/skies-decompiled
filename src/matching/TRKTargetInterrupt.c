typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TRKEvent {
    u8 eventType;
    u8 padding[11];
} TRKEvent;

typedef struct TRKStepStatus {
    int active;
    u8 type;
    u8 padding[3];
    u32 count;
    u32 rangeStart;
    u32 rangeEnd;
} TRKStepStatus;

extern TRKStepStatus lbl_802FBDCC;
extern u8 gTRKCPUState[];
extern u8 gTRKState[];

int fn_80257A20(int command);

int TRKTargetInterrupt(TRKEvent *event) {
    int result;

    result = 0;
    switch (event->eventType) {
    case 3:
    case 4:
        if (lbl_802FBDCC.active != 0) {
            int shouldStop;

            *(u32 *)(gTRKCPUState + 0x1F8) &= 0xFFFFFBFF;
            shouldStop = 1;
            if (lbl_802FBDCC.active != 0 &&
                (*(u32 *)(gTRKCPUState + 0x2F8) & 0xFFFF) == 0xD00) {
                switch (lbl_802FBDCC.type) {
                case 0:
                    if (lbl_802FBDCC.count != 0) {
                        shouldStop = 0;
                    }
                    break;
                case 1:
                    if (*(u32 *)(gTRKCPUState + 0x80) >= lbl_802FBDCC.rangeStart &&
                        *(u32 *)(gTRKCPUState + 0x80) <= lbl_802FBDCC.rangeEnd) {
                        shouldStop = 0;
                    }
                    break;
                }
            }

            if (shouldStop != 0) {
                lbl_802FBDCC.active = 0;
            } else {
                lbl_802FBDCC.active = 1;
                *(u32 *)(gTRKCPUState + 0x1F8) |= 0x400;
                if (lbl_802FBDCC.type == 0 || lbl_802FBDCC.type == 0x10) {
                    lbl_802FBDCC.count--;
                }
                *(u32 *)(gTRKState + 0x98) = 0;
            }
        }

        if (lbl_802FBDCC.active == 0) {
            *(u32 *)(gTRKState + 0x98) = 1;
            result = fn_80257A20(0x90);
        }
        break;
    }
    return result;
}
