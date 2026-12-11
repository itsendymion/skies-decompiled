typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionPowerLookupState {
    u8 pad_00[0x3C];
    s32 result_3C;
    u8 pad_40[4];
    s16 value_44;
} BattleActionPowerLookupState;

typedef struct BattleActionPowerLookupObject {
    u8 pad_00[0x24];
    BattleActionPowerLookupState *state_24;
} BattleActionPowerLookupObject;

typedef struct BattleActionPowerLookupData {
    u8 pad_00[0x1C];
    u32 flags_1C;
} BattleActionPowerLookupData;

typedef struct BattleActionPowerLookupSlot {
    u8 pad_00[6];
    s16 resource_06;
    u8 flag_08;
    u8 pad_09[0x17];
} BattleActionPowerLookupSlot;

typedef struct BattleActionPowerLookupStatus {
    u8 pad_00[8];
    u8 state_08;
    u8 pad_09[7];
} BattleActionPowerLookupStatus;

typedef struct BattleActionPowerLookupWeapon {
    u8 pad_00[0x1C];
    s16 power_1C;
    u8 pad_1E[0x12];
} BattleActionPowerLookupWeapon;

typedef struct BattleActionPowerLookupResource {
    u8 pad_00[0x18];
    s16 power_18;
    u8 pad_1A[0xA];
} BattleActionPowerLookupResource;

typedef struct BattleActionPowerLookupSpecial {
    u8 pad_00[0x1C];
    s16 power_1C;
    u8 pad_1E[6];
} BattleActionPowerLookupSpecial;

extern BattleActionPowerLookupObject *battle_piece_tasks[];
extern BattleActionPowerLookupData *battle_members[];
extern BattleActionPowerLookupSlot battle_command_records[];
extern BattleActionPowerLookupStatus battle_slots[];
extern const BattleActionPowerLookupWeapon magic_records[];
extern const BattleActionPowerLookupResource enemy_moves[];
extern const BattleActionPowerLookupSpecial item_records[];

void battle_action_power_lookup(s16 source, s16 target, s32 kind, s8 mode) {
    /* Retail leaves r11 uninitialized for every kind except 1, 4 and 5. */
    s16 power;

    if (battle_members[target]->flags_1C & 0x46190) {
        battle_piece_tasks[target]->state_24->value_44 = -1;
        battle_piece_tasks[target]->state_24->result_3C = -1;
        return;
    }
    switch (kind) {
    case 1:
        if (source < 4) {
            s32 index = battle_command_records[source].resource_06;
            const BattleActionPowerLookupWeapon *weapon = magic_records + index;

            power = weapon->power_1C;
        } else {
            s32 index = battle_command_records[source].resource_06;
            const BattleActionPowerLookupResource *resource = enemy_moves + index;

            power = resource->power_18;
        }
        break;
    case 4: {
        s32 index = battle_command_records[source].resource_06 - 0xF0;
        const BattleActionPowerLookupSpecial *special = item_records + index;

        power = special->power_1C;
        break;
    }
    case 5: {
        s16 index = battle_command_records[source].resource_06 + 0x24;
        const BattleActionPowerLookupResource *resource = enemy_moves + index;

        power = resource->power_18;
        break;
    }
    case 2:
    case 6:
    default:
        break;
    }
    battle_piece_tasks[target]->state_24->result_3C = power;
    battle_piece_tasks[target]->state_24->value_44 = mode;
    battle_command_records[target].flag_08 = 1;
    battle_slots[target].state_08 = 1;
}
