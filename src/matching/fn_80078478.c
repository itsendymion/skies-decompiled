typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleMoveTargetingCodeSlot {
    u32 kind_00;
    s8 rank_04;
    u8 pad_05[1];
    s16 resource_06;
    u8 pad_08[0x18];
} BattleMoveTargetingCodeSlot;

typedef struct BattleMoveTargetingCodeData {
    u8 pad_00[0x1C];
    s32 flags_1C;
} BattleMoveTargetingCodeData;

typedef struct BattleMoveTargetingCodeWeapon {
    u8 pad_00[0x16];
    u8 field_16;
    u8 pad_17[0x19];
} BattleMoveTargetingCodeWeapon;

typedef struct BattleMoveTargetingCodeResource {
    u8 pad_00[0x17];
    u8 field_17;
    u8 pad_18[0xC];
} BattleMoveTargetingCodeResource;

extern BattleMoveTargetingCodeSlot battle_command_records[];
extern BattleMoveTargetingCodeData *battle_members[];
extern BattleMoveTargetingCodeWeapon magic_records[];
extern BattleMoveTargetingCodeResource enemy_moves[];
extern u8 item_records[];

u8 battle_move_targeting_code(s32 index) {
    switch (battle_command_records[index].kind_00) {
    case 3:
        if (battle_command_records[index].rank_04 < 4) {
            return 1;
        }
        return 3;
    case 12:
        return enemy_moves[(s16)(battle_command_records[index].resource_06 + 0x24)].field_17;
    case 8: {
        s16 slot = battle_command_records[index].resource_06 - 0x3c;

        return magic_records[(s16)(slot + 0x3c)].field_16;
    }
    case 1:
    case 2: {
        s16 resource = battle_command_records[index].resource_06;
        s32 value;

        if (index >= 4) {
            return enemy_moves[resource].field_17;
        }
        value = magic_records[resource].field_16;
        if (battle_members[index]->flags_1C & 0x400000) {
            switch (value) {
            case 3:
                value = 1;
                break;
            case 4:
                value = 2;
                break;
            default:
                if (value >= 0x20 && value < 0x60) {
                    value = 0x60;
                }
                break;
            }
        }
        return value;
    }
    case 5:
        return item_records[battle_command_records[index].resource_06 * 0x24 - 0x21ad];
    }
    return 0;
}
