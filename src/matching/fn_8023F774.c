typedef unsigned short u16;
typedef unsigned int u32;

typedef struct VIState {
    char pad_00[0x18];
    u16 field_18;
    u16 field_1A;
} VIState;

extern volatile u16 __VIRegs[] : 0xCC002000;
extern VIState *lbl_80347AA0;
extern u16 lbl_803182B8[];

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

/* Same half-line sampling as fn_8023F70C: re-read the vertical count until it
 * is stable around the horizontal-count read. */
static inline u32 getCurrentHalfLine(void) {
    u32 hcount;
    u32 previous;
    u32 current;

    current = __VIRegs[0x16] & 0x7FF;
    do {
        previous = current;
        hcount = __VIRegs[0x17] & 0x7FF;
        current = __VIRegs[0x16] & 0x7FF;
    } while (previous != current);
    return ((current - 1) * 2) + ((hcount - 1) / lbl_80347AA0->field_1A);
}

static inline u32 getCurrentFieldEvenOdd(void) {
    return (getCurrentHalfLine() < lbl_80347AA0->field_18) ? 1 : 0;
}

int fn_8023F774(void) {
    int next_field;
    u32 enabled;

    enabled = OSDisableInterrupts();
    next_field = getCurrentFieldEvenOdd() ^ 1;
    OSRestoreInterrupts(enabled);
    return next_field ^ (lbl_803182B8[5] & 1);
}
