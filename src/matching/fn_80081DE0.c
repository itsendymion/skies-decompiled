typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionBeginOnTargetState {
    u8 pad_00[0x3C];
    s32 result_3C;
    u8 pad_40[4];
    s16 value_44;
    s16 value_46;
    s16 value_48;
    s16 value_4A;
} BattleActionBeginOnTargetState;

typedef struct BattleActionBeginOnTargetObject {
    u8 pad_00[0x24];
    BattleActionBeginOnTargetState *state_24;
} BattleActionBeginOnTargetObject;

typedef struct BattleActionBeginOnTargetData {
    u8 pad_00[0x14];
    s32 limit_14;
    u8 pad_18[4];
    s32 flags_1C;
} BattleActionBeginOnTargetData;

typedef struct BattleActionBeginOnTargetStatus {
    u8 pad_00[8];
    u8 state_08;
    u8 pad_09[7];
} BattleActionBeginOnTargetStatus;

typedef struct BattleActionBeginOnTargetSlot {
    u8 pad_00[8];
    u8 flag_08;
    u8 pad_09[0x17];
} BattleActionBeginOnTargetSlot;

extern BattleActionBeginOnTargetObject *battle_piece_tasks[];
extern BattleActionBeginOnTargetData *battle_members[];
extern BattleActionBeginOnTargetStatus battle_slots[];
extern BattleActionBeginOnTargetSlot battle_command_records[];

extern s32 battle_predicate_true(s16 source, s16 target);
extern s16 battle_attack_power_and_hit(s16 source, s16 target, s32 kind, s32 mode);
/* Retail passes value in r5; the selector returns its signed-byte result. */
extern s16 battle_roll_cross_side_status(s16 source, s16 target, s32 value);

/* Returns the computed value, or the selected effect result when that path runs. */
s16 battle_action_begin_on_target(s16 target, s16 source)
{
    BattleActionBeginOnTargetState *state = battle_piece_tasks[target]->state_24;
    s32 kind;
    s32 result;
    s16 value;

    state->value_44 = 0;
    state->value_46 = -1;
    state->value_48 = -1;
    state->value_4A = -1;
    kind = battle_predicate_true(source, target);
    result = kind;
    if (kind != 0) {
        if (battle_members[target]->flags_1C & 4) {
            kind = 4;
        } else if (battle_members[target]->flags_1C & 1) {
            kind = 3;
        }
    }
    battle_slots[target].state_08 = kind;
    battle_command_records[target].flag_08 = result;
    value = battle_attack_power_and_hit(source, target, kind, result);
    state->result_3C = value;
    if (value != 0) {
        if (battle_members[target]->limit_14 > value) {
            return battle_roll_cross_side_status(source, target, value);
        } else {
            battle_slots[target].state_08 = 5;
        }
    }
    return value;
}
