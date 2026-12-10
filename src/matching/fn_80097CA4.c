extern void fade_layer_set_mode(int arg0);
extern void encounter_transition_step(void *arg0);

/* Clears fade_layer_request[1] and steps encounter_transition_step. Retail returns
 * encounter_transition_step's result in r3 (field_mode_machine tests it == 1), although this
 * definition is declared void. */
void encounter_transition_step_cleared(void *arg0) {
    fade_layer_set_mode(0);
    encounter_transition_step(arg0);
}
