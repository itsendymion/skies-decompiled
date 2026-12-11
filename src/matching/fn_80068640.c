typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionValidateTargetSlot {
    u8 pad_00[6];
    s16 resource_06;
    u8 pad_08[0x18];
} BattleActionValidateTargetSlot;

typedef struct BattleActionValidateTargetStatus {
    u8 pad_00[8];
    u8 state_08;
    u8 pad_09[7];
} BattleActionValidateTargetStatus;

typedef struct BattleActionValidateTargetData {
    u8 pad_00[0x1C];
    s32 flags_1C;
} BattleActionValidateTargetData;

typedef struct BattleActionValidateTargetResource {
    u8 pad_00[0x19];
    s8 level_19;
    u8 pad_1A[0x16];
} BattleActionValidateTargetResource;

typedef struct BattleActionValidateTargetParty {
    u8 pad_00[8];
    s16 level_08;
} BattleActionValidateTargetParty;

extern BattleActionValidateTargetStatus battle_slots[];
extern BattleActionValidateTargetData *battle_members[];
extern BattleActionValidateTargetSlot battle_command_records[];
extern BattleActionValidateTargetResource magic_records[];
extern BattleActionValidateTargetParty *party_spirit;

s32 battle_action_validate_target(s16 source, s16 target) {
    BattleActionValidateTargetData *source_data = battle_members[source];
    BattleActionValidateTargetData *target_data = battle_members[target];

    battle_slots[target].state_08 = 1;
    if (source_data->flags_1C & 0x200) {
        battle_slots[target].state_08 = 0;
        battle_slots[source].state_08 = 0;
        return 0;
    }
    if (source <= 3) {
        BattleActionValidateTargetResource *resource = &magic_records[battle_command_records[source].resource_06];

        if (resource->level_19 > party_spirit->level_08) {
            battle_slots[target].state_08 = 6;
            battle_slots[source].state_08 = 6;
            return 0;
        }
    }
    if (target_data->flags_1C & 8) {
        battle_slots[target].state_08 = 4;
        return 0;
    }
    if (source <= 3) {
        if (target <= 3) {
            return 1;
        }
    } else if (target >= 4) {
        return 1;
    }
    if (target_data->flags_1C & 0x10) {
        battle_slots[target].state_08 = 2;
        return 0;
    }
    if (target_data->flags_1C & 8) {
        battle_slots[target].state_08 = 3;
    }
    return 1;
}
