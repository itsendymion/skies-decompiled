extern char encounter_draw_context_record[];
extern void *encounter_transition_draw_context;

/* Points encounter_transition_step's 0x28-byte render-state record pointer at encounter_draw_context_record. */
void encounter_transition_set_render_state(void) {
    encounter_transition_draw_context = encounter_draw_context_record;
}
