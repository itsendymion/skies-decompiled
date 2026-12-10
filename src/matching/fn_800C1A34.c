extern int forced_battle_index;
extern int forced_battle_event;
extern int forced_battle_setup_event;
extern int forced_battle_pending;
extern int forced_battle_transition;

/* Posts a script-forced encounter request (script command script_cmd_request_battle).
 * encounter_scheduler_step consumes it: D4 = request flag, D0 selects CC as the
 * previous route, C8 is the encounter passed to battle_shared_state_init_for_index. */
void encounter_request_battle(int value0, int value1, int value2, int value3) {
    forced_battle_setup_event = value0;
    /* request pending */
    forced_battle_pending = 1;
    forced_battle_event = value1;
    forced_battle_index = value2;
    forced_battle_transition = value3;
}
