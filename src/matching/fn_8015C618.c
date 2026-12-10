extern void* ship_ai_rules;
extern void arena_free_list0_clone(void* object);

/*
 * Frees and clears the resource ship_route_file_load published in ship_ai_rules.
 */
void ship_route_file_free(void) {
    arena_free_list0_clone(ship_ai_rules);
    ship_ai_rules = 0;
}
