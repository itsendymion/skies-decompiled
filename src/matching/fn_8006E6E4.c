typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn8006E6E4Entry {
    u32 field_00;
    void *data_04;
    u32 field_08;
    u32 field_0C;
} Fn8006E6E4Entry;

typedef struct Fn8006E6E4Block {
    u32 field_00;
    s16 count_04;
    s16 field_06;
    Fn8006E6E4Entry entries_08[];
} Fn8006E6E4Block;

extern void battle_archive_load_entry_model(Fn8006E6E4Entry *entry, int mode);

int battle_archive_load_all_models(Fn8006E6E4Block *block)
{
    Fn8006E6E4Entry *entry;
    s16 index;

    index = 0;
    entry = block->entries_08;
    while (index < block->count_04) {
        entry->data_04 = (void *)((u32)entry->data_04 + (u32)block);
        battle_archive_load_entry_model(entry, 0);
        entry++;
        index++;
    }

    return 0;
}
