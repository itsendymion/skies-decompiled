typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleActionPowerLookupKind4State {
    u8 pad_00[0x3C];
    s32 result_3C;
    u8 pad_40[4];
    s16 value_44;
} BattleActionPowerLookupKind4State;

typedef struct BattleActionPowerLookupKind4Object {
    u8 pad_00[0x24];
    BattleActionPowerLookupKind4State *state_24;
} BattleActionPowerLookupKind4Object;

typedef struct BattleActionPowerLookupKind4Slot {
    u8 pad_00[6];
    s16 resource_06;
    u8 flag_08;
    u8 pad_09[0x17];
} BattleActionPowerLookupKind4Slot;

typedef struct BattleActionPowerLookupKind4Status {
    u8 pad_00[8];
    u8 state_08;
    u8 pad_09[7];
} BattleActionPowerLookupKind4Status;

typedef struct BattleActionPowerLookupKind4Special {
    u8 pad_00[0x1C];
    s16 power_1C;
    u8 pad_1E[6];
} BattleActionPowerLookupKind4Special;

extern BattleActionPowerLookupKind4Object *battle_piece_tasks[];
extern BattleActionPowerLookupKind4Slot battle_command_records[];
extern BattleActionPowerLookupKind4Status battle_slots[];
extern const BattleActionPowerLookupKind4Special item_records[];

static inline s16 GetSpecialPower(s16 source) {
    s32 index = battle_command_records[source].resource_06 - 0xF0;
    const BattleActionPowerLookupKind4Special *special = item_records + index;

    return special->power_1C;
}

void battle_action_power_lookup_kind4(s16 source, s16 target, s32 kind, s8 mode) {
    s32 power;

    switch (kind) {
    case 3:
        power = kind;
        break;
    case 4:
        power = GetSpecialPower(source);
        break;
    default:
        power = kind;
        break;
    }
    battle_piece_tasks[target]->state_24->result_3C = (s16)power;
    battle_piece_tasks[target]->state_24->value_44 = mode;
    battle_command_records[target].flag_08 = 1;
    battle_slots[target].state_08 = 1;
}
