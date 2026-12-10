typedef signed int s32;

/* Returns word +0 of entry `index` in a table of 8-byte entries, or null when
 * `index >= count` (for example a frame's texture). */
void* pair_table_first_word(void* table, s32 index, s32 count) {
    void** entry;

    if (index >= count) {
        return 0;
    }

    entry = (void**)((char*)table + index * 8);
    if (entry == 0) {
        return table;
    }

    return *entry;
}
