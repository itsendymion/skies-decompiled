typedef struct BattleAiPickEnemyHighestMagicDefenceRecord {
    unsigned char pad_00[0x96];
    short field_96;
} BattleAiPickEnemyHighestMagicDefenceRecord;

extern BattleAiPickEnemyHighestMagicDefenceRecord *battle_members[];
extern int ai_target_candidates[];

int battle_slot_is_able(signed char index);
int game_rand(void);

int battle_ai_pick_enemy_highest_magic_defence(void)
{
    int index;
    int count;
    int greatest = 0;

    {
        int *choices = ai_target_candidates;

        for (index = 0; index <= 7; index++) {
            *choices = -1;
            choices++;
        }
    }

    for (index = 4; index <= 0xB; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            short value = battle_members[index]->field_96;

            if (greatest < value) {
                greatest = value;
            }
        }
    }

    count = 0;
    for (index = 4; index <= 0xB; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            short value = battle_members[index]->field_96;

            if (greatest == value) {
                ai_target_candidates[count] = index;
                count++;
            }
        }
    }

    return ai_target_candidates[game_rand() % count];
}
