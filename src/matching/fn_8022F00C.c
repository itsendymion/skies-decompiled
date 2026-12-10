extern void chunk_edit_set_texture_flag_file(void* object, int size);

void chunk_edit_set_flag_4000_file(void* object) {
    chunk_edit_set_texture_flag_file(object, 0x4000);
}
