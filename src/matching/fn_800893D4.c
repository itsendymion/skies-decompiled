typedef unsigned char u8;

extern u8 *battle_members[];
extern int ai_target_candidates[];

int battle_slot_is_able(signed char index);
int game_rand(void);

/* Fallback: random present party slot. Divides by zero if no party slot
 * is present (see the PORTING notes).
 */
static inline int PickAnySlot(void)
{
    int index;
    int count = 0;

    ai_target_candidates[0] = -1;

    for (index = 1; index <= 3; index++) {
        ai_target_candidates[index] = -1;
    }

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            ai_target_candidates[count] = index;
            count++;
        }
    }

    return ai_target_candidates[game_rand() % count];
}

/* AI target selector (ai_target_pickers[17]): a random present party slot
 * (0-3) whose status flags lack 0x80000; if none, any present party slot.
 */
int battle_ai_pick_party_without_status_80000(void)
{
    int index;
    int count = 0;

    for (index = 0; index <= 3; index++) {
        ai_target_candidates[index] = -1;
    }

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            if ((*(int *)(battle_members[index] + 0x1C) & 0x80000) == 0) {
                ai_target_candidates[count] = index;
                count++;
            }
        }
    }

    if (count != 0) {
        return ai_target_candidates[game_rand() % count];
    }

    return PickAnySlot();
}
