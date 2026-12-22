typedef signed char s8;
typedef unsigned int u32;

typedef struct Inner {
    unsigned char pad_00[0x3C];
    u32 flags_3C;
} Inner;

typedef struct State {
    unsigned char pad_00[0x24];
    Inner *inner_24;
} State;

extern State *battle_debug_root;
extern void battle_status_window_set_state(s8 value, int state);

void battle_status_window_set_step_gated(int value, int state)
{
    State *owner = battle_debug_root;

    if ((owner != 0 && (owner->inner_24->flags_3C & 0x10) != 0) ||
        (owner == 0 && (s8)value >= 0)) {
        battle_status_window_set_state((s8)value, state);
    }
}
