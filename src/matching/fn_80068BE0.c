typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionStatusRollThenDamage6950Inner {
    char pad_00[0x3c];
    s32 field_3C;
    char pad_40[4];
    s16 field_44;
    s16 field_46;
    s16 field_48;
    s16 field_4A;
} BattleActionStatusRollThenDamage6950Inner;

typedef struct BattleActionStatusRollThenDamage6950Outer {
    char pad_00[0x24];
    BattleActionStatusRollThenDamage6950Inner *inner;
} BattleActionStatusRollThenDamage6950Outer;

typedef struct BattleActionStatusRollThenDamage6950Record {
    char pad_00[0x14];
    s32 field_14;
    char pad_18[4];
    u32 flags;
} BattleActionStatusRollThenDamage6950Record;

extern BattleActionStatusRollThenDamage6950Outer *battle_piece_tasks[];
extern BattleActionStatusRollThenDamage6950Record *battle_members[];

void battle_action_status_roll(s32 arg0, s16 index, s32 arg2, s32 arg3);
void battle_action_damage(s32 arg0, s16 index, s32 arg2, s32 arg3);

void battle_action_status_roll_then_damage_6950(s32 arg0, s16 index, s32 arg2, s32 arg3) {
    s32 slot = index;
    BattleActionStatusRollThenDamage6950Outer * const *table = battle_piece_tasks;
    BattleActionStatusRollThenDamage6950Record * const *records = battle_members;
    BattleActionStatusRollThenDamage6950Inner *inner;

    inner = table[slot]->inner;

    if ((records[slot]->flags & 0x6950) && !(records[slot]->flags & 0x800)) {
        inner->field_44 = -1;
        inner->field_3C = -1;
    } else {
        battle_action_status_roll(arg0, index, arg2, arg3);
        inner->field_46 = inner->field_44;
    }

    battle_action_damage(arg0, index, arg2, 0);

    if ((records[slot]->field_14 - table[slot]->inner->field_3C) <= 0) {
        inner->field_44 = 0;
        inner->field_46 = -1;
        inner->field_48 = -1;
        inner->field_4A = -1;
    }
}
