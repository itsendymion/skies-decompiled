/* Returns 1 for actions 0x1F and 0x20, else 0 (caller: battle_actor_apply_action_value). */
int battle_action_is_1f_or_20(signed char value) {
    switch (value) {
    case 0x1F:
    case 0x20:
        return 1;
    default:
        return 0;
    }
}
