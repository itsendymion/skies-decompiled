typedef signed char s8;

extern int ai_target_candidates[];
extern int battle_slot_is_able(s8 index);
extern int game_rand(void);

static inline int random_active(void) {
    int index;
    int count;

    for (index = 0; index <= 3; index++) {
        ai_target_candidates[index] = -1;
    }

    count = 0;
    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((s8)index) != 0) {
            ai_target_candidates[count] = index;
            count++;
        }
    }

    return ai_target_candidates[game_rand() % count];
}

typedef struct Record {
    unsigned char unknown_00[0x1C];
    unsigned int flags;
    unsigned char unknown_20[0x62];
    short value;
} Record;
extern Record *battle_members[];
int battle_ai_pick_party_highest_attack(void)
{
    int index;
    int selected = -1;
    int greatest = 0;
    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((s8)index) != 0) {
            Record *record = battle_members[index];
            if (!(record->flags & 0x200) && greatest < record->value) {
                selected = index;
                greatest = record->value;
            }
        }
    }
    if (selected == -1) return random_active();
    return selected;
}
