extern int field_puzzle_look_gate;

/* Set the field_puzzle_look_gate gate; player_act_update ignores its controller-0x800 action while it is non-zero. */
void player_action_gate_set(int value) {
    field_puzzle_look_gate = value;
}
