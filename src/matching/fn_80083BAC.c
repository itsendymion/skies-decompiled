typedef signed char s8;
typedef unsigned char u8;

extern u8 board_step_candidates[];
extern void battle_board_collect_candidates(int index, void *entries, int flags);

int battle_board_pick_first_candidate(int index, int flags)
{
    u8 *entry = board_step_candidates;
    int count;

    for (count = 0; count < 12; count++) {
        *(int *)(entry + 4) = 127;
        *(s8 *)entry = -1;
        entry += 12;
    }

    battle_board_collect_candidates(index, board_step_candidates, flags);
    return *(s8 *)board_step_candidates;
}
