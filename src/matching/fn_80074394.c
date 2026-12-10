extern void battle_ninja_tree_count_objects(void* object, short* value);

/* Counts the nodes of a tree: zeroes *value, then battle_ninja_tree_count_objects adds one
   per node reachable through the +0x2C/+0x30 links. */
void battle_tree_count_nodes(void* object, short* value) {
    *value = 0;
    battle_ninja_tree_count_objects(object, value);
}
