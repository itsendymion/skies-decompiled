extern int battle_board_pick_first_candidate(int index, int value);

int battle_ai_pick_target_either_side(int index) {
    return battle_board_pick_first_candidate(index, 3);
}
