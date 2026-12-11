typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleSlotRandomProgressTestState {
    u8 state_0;
    u8 pad_1;
    s8 value_2;
    s8 value_3;
} BattleSlotRandomProgressTestState;

typedef struct BattleSlotRandomProgressTestRecord {
    u8 pad_0[0x88];
    s16 value_88;
} BattleSlotRandomProgressTestRecord;

extern BattleSlotRandomProgressTestRecord *battle_members[];
extern u8 vyse_titles[];
extern u8 game_progress[];
extern int battle_initiative;
extern BattleSlotRandomProgressTestState *party_spirit;

extern s8 party_work_out_vyse_title(void);
extern int game_rand(void);

int battle_slot_random_progress_test(int index)
{
    int value;
    int ratio;
    int remainder = game_rand() % 101;

    if (index < 4) {
        if (battle_initiative == 2) {
            return 1;
        }

        value = party_spirit->value_2;
        if (value == -1) {
            int state_value = party_spirit->state_0;
            int slot = (s8)game_progress[0x328 + index];
            int slot_index = slot;
            s8 level = (s8)game_progress[(slot_index * 0x5C) + 0xB];

            value = (0x50 - state_value) + (level << 2);
            if (*(s8 *)(game_progress + 0x328 + index) == 0) {
                value += *(s16 *)(vyse_titles + ((s8)party_work_out_vyse_title() * 0x22) + 0x20);
            }
        }
    } else {
        value = party_spirit->value_3;
        if (value == -1) {
            int numerator = battle_members[0]->value_88;
            int denominator = battle_members[index]->value_88;

            ratio = numerator * 0x64;
            ratio /= denominator;
            value = 0xC8 - ratio;
        }
    }

    return value >= remainder;
}
