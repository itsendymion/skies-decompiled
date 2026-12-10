extern int effect_transition_stage;
extern int encounter_transition_state;

/* Restarts the encounter_transition_step state machine (state encounter_transition_state) and clears
 * effect_transition_stage. */
void encounter_transition_restart(void) {
    encounter_transition_state = 0;
    effect_transition_stage = 0;
}
