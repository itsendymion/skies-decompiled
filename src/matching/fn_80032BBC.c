typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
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
extern s32 current_battle_phase;

extern s16 battle_slot_activity_mode(s16 index);
extern void battle_status_window_clear_activity(s16 index);
extern void battle_status_window_mark_active(s16 index);

void battle_status_window_show_or_hide_gated(int value, int state)
{
    State *owner = battle_debug_root;

    if ((owner != 0 && (owner->inner_24->flags_3C & 0x10) != 0) ||
        (owner == 0 && (s8)value >= 0)) {
        s8 index = (s8)value;
        s16 kind = battle_slot_activity_mode(index);

        if (kind >= 3 || kind < 1) {
            if (state != 0) {
                if (current_battle_phase >= 10 || current_battle_phase < 7) {
                    battle_status_window_mark_active(index);
                }
            } else {
                battle_status_window_clear_activity(index);
            }
        }
    }
}
