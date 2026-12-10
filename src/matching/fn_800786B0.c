/* qsort comparator (game_qsort) for skill menu entries: ascending by the
   s16 at +2 (SkillEntry.cost in the callers battle_skill_menu_fill/fn_8007BC6C). */
int battle_skill_menu_compare(short *arg0, short *arg1) {
    return arg0[1] - arg1[1];
}
