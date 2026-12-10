typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80015728Inner {
    char pad_0[0x6];
    s16 type;
    char pad_8[0x48];
    u32 flags;
    char pad_54[0xE0];
    s32 state;
} Fn80015728Inner;

typedef struct Fn80015728Middle {
    char pad_0[0x4C];
    Fn80015728Inner *inner;
} Fn80015728Middle;

typedef struct Fn80015728Entry {
    char pad_0[0x24];
    Fn80015728Middle *middle;
} Fn80015728Entry;

typedef struct Fn80015728Globals {
    char pad_0[0x6C];
    u32 flags;
} Fn80015728Globals;

extern Fn80015728Entry *battle_character_tasks[];
extern Fn80015728Globals battle_state;
extern s32 current_battle_phase;
extern s16 battle_slot_wait_bits;

s32 battle_resources_ready(void);
s32 battle_selector_next_usable(void);

s32 battle_pending_flag_task_allowed(void) {
    s32 type;
    Fn80015728Inner *inner;
    signed char i;

    if (battle_resources_ready() == 0) {
        return 0;
    }
    if (battle_slot_wait_bits != 0) {
        return 0;
    }
    if ((battle_state.flags & 0x400) != 0) {
        return 0;
    }
    if (battle_selector_next_usable() < 0) {
        return 0;
    }
    if (current_battle_phase == 7) {
        return 0;
    }

    for (i = 0; i < 12; i++) {
        Fn80015728Entry *entry = battle_character_tasks[i];

        if (entry != 0) {
            inner = entry->middle->inner;
            type = inner->type;

            if (type == 0xE && inner->state != 1) {
                return 0;
            }
            if ((inner->flags & 0x40000000) != 0 && type != 0xE) {
                return 0;
            }
        }
    }

    return 1;
}
