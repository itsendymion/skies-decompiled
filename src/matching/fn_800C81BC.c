extern void* model_load_register_textures(void* value);

/* Board tile load callback (world_cell_files_request via file_request_queue_read_with_callback): replaces the
 * loaded resource at +4 with its relocated form from model_load_register_textures. */
void board_tile_load_callback(void* unused, void* object) {
    void** slot = (void**)((unsigned char*)object + 4);
    *slot = model_load_register_textures(*slot);
}
