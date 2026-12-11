typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionStatusRollThenDamage2150Inner {
    char pad_00[0x3C];
    s32 field_3C;
    char pad_40[4];
    s16 field_44;
    s16 field_46;
    s16 field_48;
    s16 field_4A;
} BattleActionStatusRollThenDamage2150Inner;

typedef struct BattleActionStatusRollThenDamage2150Outer {
    char pad_00[0x24];
    BattleActionStatusRollThenDamage2150Inner *inner_24;
} BattleActionStatusRollThenDamage2150Outer;

typedef struct BattleActionStatusRollThenDamage2150Record {
    char pad_00[0x14];
    s32 field_14;
    char pad_18[4];
    u32 flags_1C;
} BattleActionStatusRollThenDamage2150Record;

extern BattleActionStatusRollThenDamage2150Outer *battle_piece_tasks[];
extern BattleActionStatusRollThenDamage2150Record *battle_members[];

extern void battle_action_status_roll(s32 arg0, s16 index, s32 arg2, s32 arg3);
extern void battle_action_damage(s32 arg0, s16 index, s32 arg2, s32 arg3);

void battle_action_status_roll_then_damage_2150(s32 arg0, s16 index, s32 arg2, s32 arg3) {
    s32 slot = index;
    BattleActionStatusRollThenDamage2150Outer **table = battle_piece_tasks;
    BattleActionStatusRollThenDamage2150Record **records = battle_members;
    BattleActionStatusRollThenDamage2150Inner *inner = table[slot]->inner_24;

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
