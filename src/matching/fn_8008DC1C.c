typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleTargetValidityForActorStatus {
    s32 type_00;
    s8 partner_04;
    u8 pad_05;
    s16 value_06;
    u8 pad_08[0x18];
} BattleTargetValidityForActorStatus;

typedef struct BattleTargetValidityForActorData {
    u8 pad_00[2];
    s16 id_02;
} BattleTargetValidityForActorData;

typedef struct BattleTargetValidityForActorObject {
    u8 pad_00[0x24];
    BattleTargetValidityForActorData *data_24;
} BattleTargetValidityForActorObject;

typedef struct BattleTargetValidityForActorEntity {
    u8 pad_00[0x1C];
    u32 flags_1C;
} BattleTargetValidityForActorEntity;

typedef struct BattleTargetValidityForActorMiddle {
    u8 pad_00[0x4C];
    BattleTargetValidityForActorData *state_4C;
} BattleTargetValidityForActorMiddle;

typedef struct BattleTargetValidityForActorActor {
    u8 pad_00[0x24];
    BattleTargetValidityForActorMiddle *middle_24;
} BattleTargetValidityForActorActor;

extern BattleTargetValidityForActorStatus battle_command_records[];
extern BattleTargetValidityForActorObject *battle_piece_tasks[];
extern BattleTargetValidityForActorEntity *battle_members[];
extern s8 acting_battle_slot;

extern u8 battle_move_targeting_code(s32 index);
extern s32 flags_count_set_of_22(void);
extern BattleTargetValidityForActorActor *battle_character_find_by_id_or_first(s8 index);

s32 battle_target_validity_for_actor(s16 target)
{
    s32 type;
    s32 result;
    s8 partner;
    s32 kind;
    s32 flags;
    s16 id;

    result = 0;
    type = battle_command_records[acting_battle_slot].type_00;
    id = battle_piece_tasks[acting_battle_slot]->data_24->id_02;
    if (id == 0x8A || id == 0x8B) {
        id = battle_piece_tasks[target]->data_24->id_02;
        if (id == 0x8A || id == 0x8B) {
            switch (type) {
            case 3:
                return 4;
            case 0xC:
                if (battle_command_records[acting_battle_slot].value_06 == 0x37) {
                    return 4;
                }
                break;
            }
        }
    }
    partner = battle_command_records[acting_battle_slot].partner_04;
    kind = battle_move_targeting_code(acting_battle_slot);
    switch (type) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 8:
    case 0xB:
    case 0xC:
        switch (kind) {
        case 0:
        case 5:
            break;
        case 1:
        case 3:
            if (target == partner) {
                result = 1;
            }
            break;
        case 2:
            if (target < 4) {
                result = 1;
            }
            break;
        case 4:
            if (battle_command_records[target].type_00 == 0xB && type == 8) {
                return 3;
            }
            if (target >= 4) {
                result = 1;
            }
            break;
        case 6:
            if (type == 8) {
                flags = flags_count_set_of_22();
                if (target >= 4) {
                    if (flags & 0xFF) {
                        result = 1;
                    }
                } else if (flags & 0xFF00) {
                    result = 2;
                }
                return result;
            }
            result = 1;
            break;
        default:
            if (kind >= 0x20 && kind < 0x60) {
                if (target >= 4) {
                    result = 1;
                }
            } else if (kind >= 0x60) {
                if (target < 4) {
                    result = 1;
                }
            } else {
                result = 1;
            }
            break;
        }
        break;
    }
    if (result != 0) {
        flags = battle_members[acting_battle_slot]->flags_1C;
        if ((flags & 0x800) == 0) {
            if (target < 4) {
                if (acting_battle_slot < 4 && (flags & 0x400000) == 0) {
                    result = 2;
                }
            } else if (target >= 4) {
                if (acting_battle_slot >= 4) {
                    result = 2;
                }
            }
        }
    } else if (type == 1 && battle_character_find_by_id_or_first((s8)target)->middle_24->state_4C->id_02 == 0x39) {
        result = 5;
    }
    return result;
}
