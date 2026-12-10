extern char party_gauge_animator[];
extern void battle_gauge_animate_value(void* state);

/* Steps the shared gauge animator party_gauge_animator (battle_gauge_animate_value); the float
   result is unused. */
void battle_gauge_step_animator(void) {
    battle_gauge_animate_value(party_gauge_animator);
}
