typedef unsigned short u16;
typedef unsigned int u32;

typedef struct VIState {
    char pad_00[0x18];
    u16 field_18;
    u16 field_1A;
} VIState;

extern VIState *lbl_80347AA0;

int fn_8023F70C(void) {
    volatile u16 *base;
    u32 current;
    u32 previous;
    volatile u16 *sample = (volatile u16 *)0xCC002000;
    u32 hcount;
    VIState *state;

    current = *(sample += 0x16) & 0x7FF;
    base = (volatile u16 *)0xCC002000;
    do {
        previous = current;
        hcount = base[0x17] & 0x7FF;
        current = *sample & 0x7FF;
    } while (previous != current);

    state = lbl_80347AA0;
    return (((current - 1) * 2) + ((hcount - 1) / state->field_1A)) < state->field_18 ? 1 : 0;
}
