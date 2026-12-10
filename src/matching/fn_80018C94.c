extern void draw_context_pop(int arg0);
extern void fog_turn_off(void);

/* Pops the draw context pushed by battle_character_push_draw_context and resets the colour effect. */
void battle_character_pop_draw_context(void) {
    draw_context_pop(0);
    fog_turn_off();
}
