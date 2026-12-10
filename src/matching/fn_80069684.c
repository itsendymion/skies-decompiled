extern void battle_action_damage(void* object, int first, int second, int third);

/* Battle action handler for mode 0x41 (battle_action_handlers[65], called by
   battle_action_dispatch as (source, target, kind, mode)): damage roll with value 0. */
void battle_action_damage_value_0(void* object, int first, int second) {
    battle_action_damage(object, first, second, 0);
}
