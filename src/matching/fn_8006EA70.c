extern void battle_resource_node_find_or_load(void *first, void *second, void *third, int mode);

void battle_resource_node_from_memory(void *first, void *second, void *third, int mode) {
    battle_resource_node_find_or_load(first, second, third, mode);
}
