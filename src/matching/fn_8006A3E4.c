typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct Fn8006A3E4Actor {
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
} Fn8006A3E4Actor;

typedef struct Fn8006A3E4Result {
    u8 pad_00[0x44];
    s16 value_44;
    s16 first_46;
    s16 second_48;
    s16 third_4A;
} Fn8006A3E4Result;

typedef struct Fn8006A3E4Object {
    u8 pad_00[0x24];
    Fn8006A3E4Result *result_24;
} Fn8006A3E4Object;

typedef struct Fn8006A3E4Slot {
    u8 pad_00[0x06];
    s16 resource_06;
    u8 pad_08[0x18];
} Fn8006A3E4Slot;

typedef struct Fn8006A3E4Weapon {
    u8 pad_00[0x20];
    u8 element_20;
    u8 pad_21[0x0F];
} Fn8006A3E4Weapon;

typedef struct Fn8006A3E4Item {
    u8 pad_00[0x22];
    s16 element_22;
} Fn8006A3E4Item;

typedef struct Fn8006A3E4Resource {
    u8 pad_00[0x1E];
    s8 attack_index_1E;
    s8 defense_index_1F;
    u8 pad_20[0x01];
    u8 element_21;
    u8 pad_22[0x02];
} Fn8006A3E4Resource;

extern Fn8006A3E4Actor *battle_members[];
extern Fn8006A3E4Object *battle_piece_tasks[];
extern Fn8006A3E4Slot battle_command_records[];
extern Fn8006A3E4Weapon magic_records[];
extern Fn8006A3E4Item item_records[];
extern Fn8006A3E4Resource enemy_moves[];

extern s32 battle_roll_success_scaled(s16 attack, s16 defense, s8 skill, s8 element);

static inline void fn_8006A3E4_stat(s16 *stat, Fn8006A3E4Actor *actor, s32 index)
{
    if (index < 0x10) {
        *stat = actor->stats_80[index];
    } else {
        *stat = actor->stats_74[index];
    }
}

void battle_action_roll_three_status_effects(s16 source, s16 target, s32 kind, s8 flag)
{
    Fn8006A3E4Actor *attacker;
    Fn8006A3E4Actor *defender;
    s16 attack;
    s16 defense;
    s8 element;
    Fn8006A3E4Result *result;

    attacker = battle_members[source];
    defender = battle_members[target];
    switch (kind) {
    case 1:
        if (source < 4) {
            s32 index = battle_command_records[source].resource_06;
            Fn8006A3E4Weapon *weapon = magic_records + index;

            attack = attacker->attack_82;
            defense = defender->defense_98;
            element = (s8)weapon->element_20;
        } else {
            s32 index = battle_command_records[source].resource_06;
            Fn8006A3E4Resource *resource = enemy_moves + index;

            fn_8006A3E4_stat(&attack, attacker, resource->attack_index_1E);
            fn_8006A3E4_stat(&defense, defender, resource->defense_index_1F);
            element = (s8)resource->element_21;
        }
        break;
    case 4: {
        s32 index = battle_command_records[source].resource_06 - 0xF0;
        Fn8006A3E4Item *item = item_records + index;

        attack = 1;
        defense = 1;
        element = (s8)item->element_22;
        break;
    }
    case 5: {
        s16 index = battle_command_records[source].resource_06 + 0x24;
        Fn8006A3E4Resource *resource = enemy_moves + index;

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
