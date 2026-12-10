extern int flag_425_test(int value);

/* Ship-bonus condition 6 (ship_bonus_conditions): event flag bit 0x42E is set. */
int ship_bonus_condition_flag_42e(void) {
    /* flag bit 0x425 + 9 */
    return flag_425_test(9) != 0;
}
