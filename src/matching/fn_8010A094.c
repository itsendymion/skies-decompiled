extern void* field_record_index;
extern void arena_free_list0_clone(void* object);

/* Free the lookup index table field_record_index and clear the pointer. */
void field_index_free(void) {
    arena_free_list0_clone(field_record_index);
    field_record_index = 0;
}
