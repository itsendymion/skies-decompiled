extern void battle_stage_load_models_and_buffers(void);
extern void battle_float_states_init(void);

void battle_stage_load_and_init_states(void) {
    battle_stage_load_models_and_buffers();
    battle_float_states_init();
}
