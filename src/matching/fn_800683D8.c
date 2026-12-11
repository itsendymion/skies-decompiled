typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleActionDispatchState {
    u8 pad_00[0x3C];
    s32 result_3C;
    u8 pad_40[4];
    s16 value_44;
    s16 value_46;
    s16 value_48;
    s16 value_4A;
} BattleActionDispatchState;

typedef struct BattleActionDispatchObject {
    u8 pad_00[0x24];
    BattleActionDispatchState *state_24;
} BattleActionDispatchObject;

typedef struct BattleActionDispatchData {
    u8 pad_00[0x1C];
    s32 flags_1C;
} BattleActionDispatchData;

typedef struct BattleActionDispatchStatus {
    u8 pad_00[8];
    u8 state_08;
    u8 pad_09[7];
} BattleActionDispatchStatus;

typedef struct BattleActionDispatchSlot {
    u8 pad_00[6];
    s16 resource_06;
    u8 pad_08[0x18];
} BattleActionDispatchSlot;

typedef struct BattleActionDispatchWeapon {
    u8 pad_00[0x18];
    s8 field_18;
    u8 pad_19[0x17];
} BattleActionDispatchWeapon;

typedef struct BattleActionDispatchResource {
    u8 pad_00[0x15];
    s8 field_15;
    u8 pad_16[0xE];
} BattleActionDispatchResource;

extern BattleActionDispatchObject *battle_piece_tasks[];
extern BattleActionDispatchData *battle_members[];
extern BattleActionDispatchStatus battle_slots[];
extern BattleActionDispatchSlot battle_command_records[];
extern BattleActionDispatchWeapon magic_records[];
extern BattleActionDispatchResource enemy_moves[];
extern void (*battle_action_handlers[])(s16 source, s16 target, s32 kind, s8 mode);

extern s32 battle_slot_is_able(s8 index);
extern s32 battle_action_validate_target(s16 source, s16 target);

s32 battle_action_dispatch(s16 source, s16 target, s32 kind, s8 mode) {
    battle_piece_tasks[target]->state_24->value_44 = -1;
    battle_piece_tasks[target]->state_24->value_46 = -1;
    battle_piece_tasks[target]->state_24->value_48 = -1;
    battle_piece_tasks[target]->state_24->value_4A = -1;
    battle_piece_tasks[target]->state_24->result_3C = -1;
    if (mode != 0x1B && mode != 0x1C && mode != 0x2F && mode != 0x27 && battle_slot_is_able(target) == 0) {
        return 0;
    }
    if (battle_members[target]->flags_1C & 0x10) {
        battle_slots[target].state_08 = 4;
        return 0;
    }
    if (kind == 1 || kind == 2 || kind == 3) {
        s16 resource;

        battle_slots[source].state_08 = 1;
        resource = battle_command_records[source].resource_06;
        if (source < 4) {
            BattleActionDispatchWeapon *weapon = magic_records + resource;

            if (weapon->field_18 == 0 && battle_action_validate_target(source, target) == 0) {
                return 0;
            }
        } else {
            BattleActionDispatchResource *entry = enemy_moves + resource;

            if (entry->field_15 == 1 && battle_action_validate_target(source, target) == 0) {
                return 0;
            }
        }
    }
    if (kind == 5) {
        BattleActionDispatchResource *resource = enemy_moves + (battle_command_records[source].resource_06 + 0x24);

        if (resource->field_15 == 1 && battle_action_validate_target(source, target) == 0) {
            return 0;
        }
    }
    if (mode < 0) {
        return 0;
    }
    if (mode >= 0 && mode <= 0x4E) {
        battle_action_handlers[mode](source, target, kind, mode);
        return 1;
    }
    return 0;
}
