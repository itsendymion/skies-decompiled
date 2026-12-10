typedef unsigned int u32;

extern void **field_record_index;

/*
 * Return index slot field_record_index[key], or null when there is no index or the key
 * is out of range.
 */
void *field_index_get(u32 key) {
    void **table;

    table = field_record_index;
    if (table != 0 && key < 0x10000U) {
        return table[key];
    }

    return 0;
}
