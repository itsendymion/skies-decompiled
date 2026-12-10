typedef signed char s8;
typedef unsigned char u8;

extern u8 board_step_candidates[];
extern void battle_board_collect_candidates(int index, void *entries, int flags);

/* Fills the 12 candidate entries of board_step_candidates through battle_board_collect_candidates
   (sorted), then returns the slot byte of the last entry with a distance
   (+4 != 127), or -1. Caller: battle_ai_target_selector (flags 1). */
int battle_board_pick_last_candidate(int index, int flags)
{
    u8 *entry = board_step_candidates;
    int count;

    for (count = 0; count < 12; count++) {
        /* 127 marks an empty entry; the slot byte is -1. */
        *(int *)(entry + 4) = 127;
        *(s8 *)entry = -1;
        entry += 12;
    }

    battle_board_collect_candidates(index, board_step_candidates, flags);

    entry = board_step_candidates + 0x84;
    for (count = 11; count >= 0; count--) {
        if (*(int *)(entry + 4) != 127) {
            return *(s8 *)(board_step_candidates + count * 12);
        }
        entry -= 12;
    }

    return -1;
}
