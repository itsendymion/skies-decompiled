extern int *battle_resource_registry;

/* Empties the resource entry table: entry 0's id = -1 (terminator). */
void battle_resource_entries_clear(void) {
    battle_resource_registry[0] = -1;
}
