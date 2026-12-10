extern void texcoord_table_apply(void* handle, int arg1, int arg2);
extern void arena_free_list0_clone(void* handle);

void texcoord_table_free(void* handle) {
    texcoord_table_apply(handle, 0, 0);
    arena_free_list0_clone(handle);
}
