typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn8006AA40Inner {
    char pad_00[0x3C];
    s32 field_3C;
    char pad_40[4];
    s16 field_44;
    s16 field_46;
    s16 field_48;
    s16 field_4A;
} Fn8006AA40Inner;

typedef struct Fn8006AA40Outer {
    char pad_00[0x24];
    Fn8006AA40Inner *inner_24;
} Fn8006AA40Outer;

typedef struct Fn8006AA40Record {
    char pad_00[0x14];
    s32 field_14;
    char pad_18[4];
    u32 flags_1C;
} Fn8006AA40Record;

extern Fn8006AA40Outer *battle_piece_tasks[];
extern Fn8006AA40Record *battle_members[];

extern void battle_action_status_roll(s32 arg0, s16 index, s32 arg2, s32 arg3);
extern void battle_action_damage(s32 arg0, s16 index, s32 arg2, s32 arg3);

void battle_action_status_roll_then_damage_2150(s32 arg0, s16 index, s32 arg2, s32 arg3) {
    s32 slot = index;
    Fn8006AA40Outer **table = battle_piece_tasks;
    Fn8006AA40Record **records = battle_members;
    Fn8006AA40Inner *inner = table[slot]->inner_24;

    if (records[slot]->flags_1C & 0x2150) {
        inner->field_44 = -1;
        inner->field_3C = -1;
    } else {
        battle_action_status_roll(arg0, index, arg2, arg3);
        inner->field_46 = inner->field_44;
    }

    battle_action_damage(arg0, index, arg2, 0);
    if ((records[slot]->field_14 - table[slot]->inner_24->field_3C) <= 0) {
        inner->field_44 = 0;
        inner->field_46 = -1;
        inner->field_48 = -1;
        inner->field_4A = -1;
    }
}
