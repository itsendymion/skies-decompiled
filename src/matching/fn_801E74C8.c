extern int actor_draw_state;

/* Sets state word actor_draw_state (script command script_cmd_set_actor_draw_state passes 0 or -1). */
void actor_draw_set_state_word(int arg0) {
    actor_draw_state = arg0;
}
