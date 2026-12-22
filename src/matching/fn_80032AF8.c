typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Inner {
    unsigned char pad_00[0x3C];
    u32 flags_3C;
} Inner;

typedef struct State {
    unsigned char pad_00[0x24];
    Inner* inner_24;
} State;

extern State* battle_debug_root;
extern void battle_status_window_setters(s8 value, u16 other);

void battle_status_window_set_mask_gated(int value, int other) {
    State* state = battle_debug_root;

    if ((state != 0 && (state->inner_24->flags_3C & 0x10) != 0) ||
        (state == 0 && (s8)value >= 0)) {
        battle_status_window_setters((s8)value, (u16)other);
    }
}
