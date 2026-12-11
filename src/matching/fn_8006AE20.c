typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleActionResolvePowerResult {
    u8 pad_00[0x3C];
    s32 damage_3C;
    u8 pad_40[0x04];
    s16 value_44;
} BattleActionResolvePowerResult;

typedef struct BattleActionResolvePowerObject {
    u8 pad_00[0x24];
    BattleActionResolvePowerResult *result_24;
} BattleActionResolvePowerObject;

typedef struct BattleActionResolvePowerSlot {
    u8 pad_00[0x06];
    s16 resource_06;
    u8 hit_08;
    u8 pad_09[0x17];
} BattleActionResolvePowerSlot;

typedef struct BattleActionResolvePowerStatus {
    u8 pad_00[0x08];
    u8 state_08;
    u8 pad_09[0x07];
} BattleActionResolvePowerStatus;

typedef struct BattleActionResolvePowerWeapon {
    u8 pad_00[0x1C];
    s16 power_1C;
    u8 pad_1E[0x12];
} BattleActionResolvePowerWeapon;

typedef struct BattleActionResolvePowerItem {
    u8 pad_00[0x1C];
    s16 power_1C;
    u8 pad_1E[0x06];
} BattleActionResolvePowerItem;

typedef struct BattleActionResolvePowerResource {
    u8 pad_00[0x18];
    s16 power_18;
    u8 pad_1A[0x0A];
} BattleActionResolvePowerResource;

typedef struct BattleActionResolvePowerEncounter {
    u8 pad_00[0x06];
    s16 level_06;
} BattleActionResolvePowerEncounter;

extern BattleActionResolvePowerObject *battle_piece_tasks[];
extern BattleActionResolvePowerSlot battle_command_records[];
extern BattleActionResolvePowerStatus battle_slots[];
extern const BattleActionResolvePowerWeapon magic_records[];
extern const BattleActionResolvePowerItem item_records[];
extern const BattleActionResolvePowerResource enemy_moves[];
extern BattleActionResolvePowerEncounter *party_spirit;

extern s32 flags_count_set_of_22(void);

void battle_action_resolve_power(s16 source, s16 target, s32 kind, s8 flag)
{
    s16 value;
    s32 roll;

    switch (kind) {
    case 1:
        if (source < 4) {
            s32 index = battle_command_records[source].resource_06;
            const BattleActionResolvePowerWeapon *weapon = magic_records + index;

            value = weapon->power_1C;
        } else {
            s32 index = battle_command_records[source].resource_06;
            const BattleActionResolvePowerResource *resource = enemy_moves + index;

            value = resource->power_18;
        }
        break;
    case 3:
        roll = flags_count_set_of_22();
        value = party_spirit->level_06 * ((roll >> 8) & 0xFF) * 10;
        break;
    case 4: {
        s32 index = battle_command_records[source].resource_06 - 0xF0;
        const BattleActionResolvePowerItem *item = item_records + index;

        value = item->power_1C;
        break;
    }
    case 5: {
        s16 index = battle_command_records[source].resource_06 + 0x24;
        const BattleActionResolvePowerResource *resource = enemy_moves + index;

        value = resource->power_18;
        break;
    }
    case 2:
    case 6:
    default:
        break;
    }
    battle_command_records[target].hit_08 = 1;
    battle_slots[target].state_08 = 1;
    battle_piece_tasks[target]->result_24->damage_3C = value;
    battle_piece_tasks[target]->result_24->value_44 = flag;
}
