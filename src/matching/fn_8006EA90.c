extern void battle_resource_node_find_or_load(void *arg0, void *arg1, void *arg2, int arg3);

/* Finds or loads a named resource node with no payload. battle_model_reference_fill reads
   the s16 reference count that battle_resource_node_find_or_load leaves in r3. */
void battle_resource_node_find_or_load_empty(void *arg0, void *arg1, void *arg2) {
    battle_resource_node_find_or_load(arg0, arg1, arg2, 0);
}
