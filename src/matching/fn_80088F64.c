typedef unsigned char u8;
typedef signed short s16;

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

    for (index = 0; index <= 3; index++) {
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

/* AI target selector (ai_target_pickers[21]): the present party slot without
 * status bit 0x80000 that has the greatest positive s16 at +0x94 (first
 * tie kept); otherwise a random present party slot.
 */
int battle_ai_pick_party_highest_magic(void)
{
    int index;
    int best = -1;
    int bestValue = 0;

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            u8 *record = battle_members[index];

            /* Skip slots with status bit 0x80000 in flags_1C (+0x1C). */
            if ((*(int *)(record + 0x1C) & 0x80000) == 0) {
                if (bestValue < *(s16 *)(record + 0x94)) {
                    best = index;
                    bestValue = *(s16 *)(record + 0x94);
                }
            }
        }
    }

    if (best == -1) {
        return PickAnySlot();
    }

    return best;
}
