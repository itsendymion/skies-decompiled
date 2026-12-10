typedef signed char s8;

extern int ai_target_candidates[];
extern int battle_slot_is_able(s8 index);
extern int game_rand(void);

int battle_ai_pick_enemy_random(void) {
    int index;
    int count;

    for (index = 0; index <= 7; index++) {
        ai_target_candidates[index] = -1;
    }

    count = 0;
    for (index = 4; index <= 0xB; index++) {
        if (battle_slot_is_able((s8)index) != 0) {
            ai_target_candidates[count] = index;
            count++;
        }
    }

    return ai_target_candidates[game_rand() % count];
}
