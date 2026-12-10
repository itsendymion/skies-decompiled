extern int flag_425_test(int value);

/* Ship-bonus condition 7 (ship_bonus_conditions): event flag bit 0x42D is set. */
int ship_bonus_condition_flag_42d(void) {
    /* flag bit 0x425 + 8 */
    return flag_425_test(8) != 0;
}
