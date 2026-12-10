extern void battle_ninja_tree_show_or_hide(void* object, int enabled);

/* Forwarding wrapper: shows or hides a node tree through battle_ninja_tree_show_or_hide.
   Callers: battle_piece_knock_off_task, battle_afterimage_command_task. */
void ninja_tree_show_or_hide_forward(void* object, int enabled) {
    battle_ninja_tree_show_or_hide(object, enabled);
}
