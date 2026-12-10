extern void chunk_edit_write_material_file(void* object, int index, int enabled);

/* Forward an indexed enable-state update to chunk_edit_write_material_file. */
void chunk_edit_write_material_file_forward(void* object, int index, int enabled) {
    chunk_edit_write_material_file(object, index, enabled);
}
