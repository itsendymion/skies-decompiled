extern void ship_battle_apply_result(void* object);

/*
 * Runs the battle result distribution ship_battle_apply_result (which takes no arguments).
 */
void ship_battle_distribute_results(void* object) {
    ship_battle_apply_result(object);
}
