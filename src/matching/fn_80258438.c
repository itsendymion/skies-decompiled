typedef unsigned char u8;
typedef unsigned int u32;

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

static inline int TRKTargetDoStep(void) {
    lbl_802FBDCC.active = 1;
    *(u32 *)(gTRKCPUState + 0x1F8) |= 0x400;

    if (lbl_802FBDCC.type == 0 || lbl_802FBDCC.type == 0x10) {
        lbl_802FBDCC.count--;
    }

    *(u32 *)(gTRKState + 0x98) = 0;
    return 0;
}

int fn_80258438(u32 rangeStart, u32 rangeEnd, int stepOver) {
    int error = 0;

    if (stepOver) {
        error = 0x703;
    } else {
        lbl_802FBDCC.type = 1;
        lbl_802FBDCC.rangeStart = rangeStart;
        lbl_802FBDCC.rangeEnd = rangeEnd;
        error = TRKTargetDoStep();
    }

    return error;
}
