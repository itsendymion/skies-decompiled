extern unsigned int stage_block_found;

/*
 * Returns 1 when the last arena_find_or_allocate_stage_block stage-block lookup had to allocate a
 * new block, 0 when the block already existed (stage_block_found = found flag).
 */
int arena_stage_block_was_allocated(void) {
    return !(int)stage_block_found;
}
