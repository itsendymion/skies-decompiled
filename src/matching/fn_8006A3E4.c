typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BattleActionRollThreeStatusEffectsActor {
    u8 pad_00[0x1C];
    u32 flags_1C;
    u8 pad_20[0x20];
    s16 skill_40;
    u8 pad_42[0x04];
    s16 skill_46;
    s16 skill_48;
    u8 pad_4A[0x2A];
    s16 stats_74[6];
    s16 stats_80[1];
    s16 attack_82;
    u8 pad_84[0x14];
    s16 defense_98;
} BattleActionRollThreeStatusEffectsActor;

typedef struct BattleActionRollThreeStatusEffectsResult {
    u8 pad_00[0x44];
    s16 value_44;
    s16 first_46;
    s16 second_48;
    s16 third_4A;
} BattleActionRollThreeStatusEffectsResult;

typedef struct BattleActionRollThreeStatusEffectsObject {
    u8 pad_00[0x24];
    BattleActionRollThreeStatusEffectsResult *result_24;
} BattleActionRollThreeStatusEffectsObject;

typedef struct BattleActionRollThreeStatusEffectsSlot {
    u8 pad_00[0x06];
    s16 resource_06;
    u8 pad_08[0x18];
} BattleActionRollThreeStatusEffectsSlot;

typedef struct BattleActionRollThreeStatusEffectsWeapon {
    u8 pad_00[0x20];
    u8 element_20;
    u8 pad_21[0x0F];
} BattleActionRollThreeStatusEffectsWeapon;

typedef struct BattleActionRollThreeStatusEffectsItem {
    u8 pad_00[0x22];
    s16 element_22;
} BattleActionRollThreeStatusEffectsItem;

typedef struct BattleActionRollThreeStatusEffectsResource {
    u8 pad_00[0x1E];
    s8 attack_index_1E;
    s8 defense_index_1F;
    u8 pad_20[0x01];
    u8 element_21;
    u8 pad_22[0x02];
} BattleActionRollThreeStatusEffectsResource;

extern BattleActionRollThreeStatusEffectsActor *battle_members[];
extern BattleActionRollThreeStatusEffectsObject *battle_piece_tasks[];
extern BattleActionRollThreeStatusEffectsSlot battle_command_records[];
extern BattleActionRollThreeStatusEffectsWeapon magic_records[];
extern BattleActionRollThreeStatusEffectsItem item_records[];
extern BattleActionRollThreeStatusEffectsResource enemy_moves[];

extern s32 battle_roll_success_scaled(s16 attack, s16 defense, s8 skill, s8 element);

static inline void fn_8006A3E4_stat(s16 *stat, BattleActionRollThreeStatusEffectsActor *actor, s32 index)
{
    if (index < 0x10) {
        *stat = actor->stats_80[index];
    } else {
        *stat = actor->stats_74[index];
    }
}

void battle_action_roll_three_status_effects(s16 source, s16 target, s32 kind, s8 flag)
{
    BattleActionRollThreeStatusEffectsActor *attacker;
    BattleActionRollThreeStatusEffectsActor *defender;
    s16 attack;
    s16 defense;
    s8 element;
    BattleActionRollThreeStatusEffectsResult *result;

    attacker = battle_members[source];
    defender = battle_members[target];
    switch (kind) {
    case 1:
        if (source < 4) {
            s32 index = battle_command_records[source].resource_06;
            BattleActionRollThreeStatusEffectsWeapon *weapon = magic_records + index;

            attack = attacker->attack_82;
            defense = defender->defense_98;
            element = (s8)weapon->element_20;
        } else {
            s32 index = battle_command_records[source].resource_06;
            BattleActionRollThreeStatusEffectsResource *resource = enemy_moves + index;

            fn_8006A3E4_stat(&attack, attacker, resource->attack_index_1E);
            fn_8006A3E4_stat(&defense, defender, resource->defense_index_1F);
            element = (s8)resource->element_21;
        }
        break;
    case 4: {
        s32 index = battle_command_records[source].resource_06 - 0xF0;
        BattleActionRollThreeStatusEffectsItem *item = item_records + index;

        attack = 1;
        defense = 1;
        element = (s8)item->element_22;
        break;
    }
    case 5: {
        s16 index = battle_command_records[source].resource_06 + 0x24;
        BattleActionRollThreeStatusEffectsResource *resource = enemy_moves + index;

        fn_8006A3E4_stat(&attack, attacker, resource->attack_index_1E);
        fn_8006A3E4_stat(&defense, defender, resource->defense_index_1F);
        element = (s8)resource->element_21;
        break;
    }
    case 2:
    case 6:
    default:
        break;
    }
    result = battle_piece_tasks[target]->result_24;
    result->value_44 = -1;
    if (battle_members[target]->flags_1C & 0x61D0) {
        result->first_46 = -1;
    } else if (battle_roll_success_scaled(attack, defense, (s8)defender->skill_40, element) == 1) {
        result->value_44 = flag;
        result->first_46 = 3;
    } else {
        result->first_46 = -1;
    }
    if (battle_members[target]->flags_1C & 0x6950) {
        result->second_48 = -1;
    } else if (battle_roll_success_scaled(attack, defense, (s8)defender->skill_46, element) == 1) {
        result->value_44 = flag;
        result->second_48 = 9;
    } else {
        result->second_48 = -1;
    }
    if (battle_members[target]->flags_1C & 0x6950) {
        result->third_4A = -1;
    } else if (battle_roll_success_scaled(attack, defense, (s8)defender->skill_48, element) == 1) {
        result->value_44 = flag;
        result->third_4A = 0xB;
    } else {
        result->third_4A = -1;
    }
}
