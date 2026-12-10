extern void arena_free_list0(void *resource);

void menu_free_optional_block(void *resource) {
    if (resource != 0) {
        arena_free_list0(resource);
    }
}
