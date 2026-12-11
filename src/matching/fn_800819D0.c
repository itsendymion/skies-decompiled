typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleSlotTryStatusOnTargetObject {
    char pad_00[0x1C];
    u32 flags_1C;
    char pad_20[0x8E];
    s16 flags_AE;
    char pad_B0[4];
    s16 chance_B4;
    char pad_B6[4];
    s16 enabled_BA;
} BattleSlotTryStatusOnTargetObject;

extern BattleSlotTryStatusOnTargetObject *battle_members[];
extern signed char battle_slots[][0x10];
extern u8 battle_command_records[][0x20];
extern int game_rand(void);

int battle_slot_try_status_on_target(s16 source, int target)
{
    s16 target_index = (s16)target;
    BattleSlotTryStatusOnTargetObject *object = battle_members[target_index];
    BattleSlotTryStatusOnTargetObject **objects = battle_members;

    if ((object->flags_1C & 0x6D00) != 0) {
        return 0;
    }

    if ((target_index < 4 && source < 4) ||
        ((s16)target >= 4 && source >= 4)) {
        return 0;
    }

    if (battle_slots[target_index][8] == 2) {
        return 0;
    }

    if ((object->flags_1C & 0x2) == 0 &&
        (object->flags_1C & 0x800000) == 0) {
        if (object->enabled_BA == 0) {
            return 0;
        }

        if (game_rand() % 100 >= object->chance_B4) {
            return 0;
        }
    }

    if (*(int *)battle_slots[source] == 7) {
        if ((objects[target_index]->flags_AE & 0x80) == 0) {
            return 0;
        }
        battle_command_records[target_index][0x0C] = 1;
    } else if ((objects[target_index]->flags_AE & 0x40) == 0) {
        battle_command_records[target_index][0x0C] = 1;
    } else {
        battle_command_records[target_index][0x0C] = 0;
    }

    if ((object->flags_1C & 0x2) != 0 ||
        (object->flags_1C & 0x800000) != 0) {
        object->chance_B4 = 100;
    } else {
        object->chance_B4 = 0;
    }

    return 1;
}
