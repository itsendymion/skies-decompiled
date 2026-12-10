typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct RelocatableEntry {
    void* pointer;
    u8 pad_04[8];
} RelocatableEntry;

typedef struct RelocatableTable {
    RelocatableEntry* entries;
    s32 count;
} RelocatableTable;

void model_file_relocate_texture_list(RelocatableTable* table, u32 base) {
    RelocatableEntry* entry;
    s32 i;

    if (table->entries == 0) {
        return;
    }

    entry = (RelocatableEntry*)((u32)table->entries + base);
    table->entries = entry;
    for (i = 0; i < table->count; i++, entry++) {
        entry->pointer = (void*)((u32)entry->pointer + base);
    }
}
