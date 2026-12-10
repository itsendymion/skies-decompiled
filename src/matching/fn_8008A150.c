extern void battle_board_pick_last_candidate(void* object, int enabled);

/* AI target selector (ai_target_pickers[0]). Retail returns battle_board_pick_last_candidate's
 * result to the table caller in r3, although this is declared void.
 */
void battle_ai_target_selector(void* object) {
    battle_board_pick_last_candidate(object, 1);
}
