typedef unsigned char u8;

extern u8 *battle_members[];
extern int ai_target_candidates[];

int battle_slot_is_able(signed char index);
int battle_ai_pick_enemy_random(int fallback);
int game_rand(void);

int battle_ai_pick_enemy_without_flags(int fallback)
{
    int index;
    int count = 0;

    for (index = 0; index <= 7; index++) {
        ai_target_candidates[index] = -1;
    }

    for (index = 4; index <= 0xB; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            short flags = *(short *)(battle_members[index] + 0xE);

            if (((flags >> 3) & 1) == 0 && (flags & 0x10) == 0) {
                ai_target_candidates[count] = index;
                count++;
            }
        }
    }

    if (count != 0) {
        return ai_target_candidates[game_rand() % count];
    }

    return battle_ai_pick_enemy_random(fallback);
}
