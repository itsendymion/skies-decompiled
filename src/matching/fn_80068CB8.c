typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionHandlerMode45Inner {
    char pad_00[0x3c];
    s32 field_3C;
    char pad_40[4];
    s16 field_44;
    s16 field_46;
    s16 field_48;
    s16 field_4A;
} BattleActionHandlerMode45Inner;

typedef struct BattleActionHandlerMode45Outer {
    char pad_00[0x24];
    BattleActionHandlerMode45Inner *inner;
} BattleActionHandlerMode45Outer;

typedef struct BattleActionHandlerMode45Record {
    char pad_00[0x14];
    s32 field_14;
    char pad_18[4];
    u32 flags;
} BattleActionHandlerMode45Record;

extern BattleActionHandlerMode45Outer *battle_piece_tasks[];
extern BattleActionHandlerMode45Record *battle_members[];

void battle_action_status_roll(s32 arg0, s16 index, s32 arg2, s32 arg3);
void battle_action_damage(s32 arg0, s16 index, s32 arg2, s32 arg3);

/*
 * Battle action handler for mode 0x45 (battle_action_handlers entry 69): unless the
 * target record's flags hit mask 0x6950, roll the status effect; then roll
 * the damage and clear the effect fields when the hit is lethal.
 */
void battle_action_handler_mode_45(s32 arg0, s16 index, s32 arg2, s32 arg3) {
    s32 slot = index;
    BattleActionHandlerMode45Outer **table = battle_piece_tasks;
    BattleActionHandlerMode45Record **records = battle_members;
    BattleActionHandlerMode45Inner *inner;

    inner = table[slot]->inner;

    /* Blocked: no status effect and no damage marker. */
    if (records[slot]->flags & 0x6950) {
        inner->field_44 = -1;
        inner->field_3C = -1;
    } else {
        /* Status-effect roll; writes value_44 / damage_3C of the result record. */
        battle_action_status_roll(arg0, index, arg2, arg3);
        inner->field_46 = inner->field_44;
    }

    /* Damage roll; writes damage_3C. */
    battle_action_damage(arg0, index, arg2, 0);

    /* Lethal hit (hp +0x14 minus damage): cancel the effect fields. */
    if ((records[slot]->field_14 - table[slot]->inner->field_3C) <= 0) {
        inner->field_44 = 0;
        inner->field_46 = -1;
        inner->field_48 = -1;
        inner->field_4A = -1;
    }
}
