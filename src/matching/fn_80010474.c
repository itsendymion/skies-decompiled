typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80010474Inner {
    s16 pad_00;
    s16 state_02;
} Fn80010474Inner;

typedef struct Fn80010474Outer {
    char pad_00[0x24];
    Fn80010474Inner *inner_24;
} Fn80010474Outer;

typedef struct Fn80010474Record {
    char pad_00[0x14];
    s32 threshold_14;
    s32 value_18;
    s32 flags_1C;
} Fn80010474Record;

extern Fn80010474Outer *battle_piece_tasks[];
extern Fn80010474Record *battle_members[];
extern s16 battle_action_id_range_group(s16 value);

void battle_slot_update_low_value_flag(s16 index) {
    s16 value;

    value = battle_members[index]->value_18;

    if (battle_action_id_range_group(battle_piece_tasks[index]->inner_24->state_02) == 0xC6) {
        value /= 2;
    } else {
        value /= 4;
    }

    if (value >= battle_members[index]->threshold_14) {
        battle_members[index]->flags_1C |= 0x8000;
    } else {
        battle_members[index]->flags_1C &= ~0x8000;
    }
}
