typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleBoardAttackResolveStatus {
    u8 pad_00[4];
    s8 partner_04;
    u8 pad_05[3];
    u8 result_08;
    s8 kind_09;
    u8 linked_0A;
    u8 target_0B;
    u8 flag_0C;
    u8 pad_0D[0x13];
} BattleBoardAttackResolveStatus;

typedef struct BattleBoardAttackResolveRuntime {
    u8 pad_00[4];
    u8 target_04;
    u8 pad_05[3];
    s8 kind_08;
    u8 pad_09;
    u8 linked_0A;
    u8 target_0B;
    u8 flag_0C;
    u8 pad_0D[3];
} BattleBoardAttackResolveRuntime;

typedef struct BattleBoardAttackResolveData {
    u8 pad_00[0x3C];
    s32 value_3C;
    u8 pad_40[4];
    s16 field_44;
    s16 field_46;
    s16 field_48;
    s16 field_4A;
} BattleBoardAttackResolveData;

typedef struct BattleBoardAttackResolveObject {
    u8 pad_00[0x24];
    BattleBoardAttackResolveData *data_24;
} BattleBoardAttackResolveObject;

typedef struct BattleBoardAttackResolveEntity {
    u8 pad_00[0x14];
    s32 limit_14;
    u8 pad_18[4];
    u32 flags_1C;
} BattleBoardAttackResolveEntity;

extern BattleBoardAttackResolveStatus battle_command_records[];
extern BattleBoardAttackResolveRuntime battle_slots[];
extern BattleBoardAttackResolveObject *battle_piece_tasks[];
extern BattleBoardAttackResolveEntity *battle_members[];

extern s32 battle_roll_hit_between_records(s16 attacker, s16 target);
extern s16 battle_attack_power_and_hit(s16 attacker, s16 target, s32 kind, s32 mode);
extern void battle_roll_cross_side_status(s16 attacker, s16 target);
extern s32 battle_slot_try_status_on_target(s16 source, s16 target);
extern void battle_slot_apply_command_to_target(s16 index);

static inline void link_targets(s16 index, u8 linked, s16 target)
{
    battle_command_records[index].linked_0A = linked;
    battle_command_records[index].target_0B = target;
    battle_slots[index].linked_0A = linked;
    battle_slots[index].target_0B = target;
    battle_slots[index].flag_0C = battle_command_records[index].flag_0C;
    battle_slots[index].target_04 = battle_command_records[index].target_0B;
}

/* Retail keeps r3 out of every scratch web after battle_attack_power_and_hit (lis r4, li r4, 5,
 * lbz r4) on all exit paths: an s32 definition with no return statement, as
 * bound_sfx_slots_service (standing allowance). The only caller (battle_slot_apply_command_to_target) ignores the value. */
s32 battle_board_attack_resolve(s16 index, s16 attacker)
{
    BattleBoardAttackResolveData *data;
    s32 result;
    s32 kind;
    s16 value;

    data = battle_piece_tasks[index]->data_24;
    data->field_44 = 0;
    data->field_46 = -1;
    data->field_48 = -1;
    data->field_4A = -1;
    kind = battle_roll_hit_between_records(attacker, index);
    result = kind;
    if (kind != 0) {
        if (battle_members[index]->flags_1C & 4) {
            kind = 4;
        } else if (battle_members[index]->flags_1C & 1) {
            kind = 3;
        }
    }
    battle_slots[index].kind_08 = kind;
    battle_command_records[index].result_08 = result;
    value = battle_attack_power_and_hit(attacker, index, kind, result);
    data->value_3C = value;
    battle_command_records[index].linked_0A = 0;
    link_targets(index, 0, index);
    if (kind != 0) {
        if (kind != 4 || (battle_members[index]->flags_1C & 0x800000)) {
            if (battle_members[index]->limit_14 > value) {
                battle_roll_cross_side_status(attacker, index);
                if (index == battle_command_records[attacker].partner_04) {
                    switch (battle_command_records[index].kind_09) {
                    case 5:
                    case 6:
                    case 0x44:
                        break;
                    default:
                        if (battle_slot_try_status_on_target(attacker, index) != 0) {
                            battle_slot_apply_command_to_target(attacker);
                            link_targets(index, 1, attacker);
                        }
                        break;
                    }
                }
            } else {
                battle_slots[index].kind_08 = 5;
                battle_command_records[index].linked_0A = 0;
                battle_slots[index].linked_0A = 0;
                battle_command_records[index].target_0B = index;
                battle_slots[index].target_0B = index;
            }
        }
    }
}
