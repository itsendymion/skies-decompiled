/* AI script target selector 22 (ai_target_pickers) with an empty body: the caller
   battle_ai_assign_enemy_command reads r3, which still holds the slot argument, so the target
   is the actor itself. */
void battle_ai_pick_self_stub(void) {
}
