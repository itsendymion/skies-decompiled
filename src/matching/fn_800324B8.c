typedef signed char s8;
typedef signed short s16;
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
extern int current_battle_phase;

extern void battle_status_window_set_state(s8 value, int state);
extern s16 battle_slot_activity_mode(s8 index);
extern void battle_status_window_set_activity(s8 index, int first, s16 state, int second);
extern void battle_status_window_mark_active(s8 index);

void battle_status_window_dispatch_gated(int value, s16 state)
{
    State *owner = battle_debug_root;

    if ((owner != 0 && (owner->inner_24->flags_3C & 0x10) != 0) ||
        (owner == 0 && (s8)value >= 0)) {
        battle_status_window_set_state((s8)value, 9);
    }

    if (state != 0) {
        s8 index = (s8)value;

        battle_slot_activity_mode(index);
        battle_status_window_set_activity(index, 1, state, 1);
    } else {
        owner = battle_debug_root;
        if ((owner != 0 && (owner->inner_24->flags_3C & 0x10) != 0) ||
            (owner == 0 && (s8)value >= 0)) {
            s8 index = (s8)value;
            s16 kind = battle_slot_activity_mode(index);

            if (kind >= 3 || kind < 1) {
                if (current_battle_phase >= 10 || current_battle_phase < 7) {
                    battle_status_window_mark_active(index);
                }
            }
        }
    }
}
