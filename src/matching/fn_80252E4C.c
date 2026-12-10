typedef unsigned int u32;

typedef struct EightByteEntry {
    u32 first;
    u32 second;
} EightByteEntry;

typedef struct EntryTable {
    void *owner;
    u32 entry_count;
    EightByteEntry *entries;
} EntryTable;

EightByteEntry *tpl_get_image(EntryTable *table, u32 index) {
    return &table->entries[index];
}
