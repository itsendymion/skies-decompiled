extern void *ship_associations;
extern void arena_free_list0_clone(void *resource);

void ship_association_array_free(void) {
    arena_free_list0_clone(ship_associations);
}
