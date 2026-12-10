extern void *chunk_edit_first_drawable_chunk(void *target, void *payload, int mode);

void *chunk_edit_first_drawable_forward(void *target, void *payload, int mode) {
    return chunk_edit_first_drawable_chunk(target, payload, mode);
}
