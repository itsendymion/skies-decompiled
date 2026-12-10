typedef unsigned short u16;
typedef unsigned int u32;

typedef struct VIState {
    char pad_00[0x18];
    u16 field_18;
    u16 field_1A;
} VIState;

extern VIState *lbl_80347AA0;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

int fn_8023F81C(void) {
    VIState *cached_state;
    u32 enabled;
    volatile u16 *base;
    u32 current;
    u32 previous;
    volatile u16 *sample;
    u32 hcount;
    u32 line;

    cached_state = lbl_80347AA0;
    enabled = OSDisableInterrupts();

    sample = (volatile u16 *)0xCC002000;
    current = *(sample += 0x16) & 0x7FF;
    base = (volatile u16 *)0xCC002000;
    do {
        previous = current;
        hcount = base[0x17] & 0x7FF;
        current = *sample & 0x7FF;
    } while (previous != current);

    line = ((current - 1) * 2) + ((hcount - 1) / lbl_80347AA0->field_1A);

    OSRestoreInterrupts(enabled);
    if (line >= cached_state->field_18) {
        line -= cached_state->field_18;
    }

    return line >> 1;
}
