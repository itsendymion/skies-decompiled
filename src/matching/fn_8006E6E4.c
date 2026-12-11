typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleArchiveLoadAllModelsEntry {
    u32 field_00;
    void *data_04;
    u32 field_08;
    u32 field_0C;
} BattleArchiveLoadAllModelsEntry;

typedef struct BattleArchiveLoadAllModelsBlock {
    u32 field_00;
    s16 count_04;
    s16 field_06;
    BattleArchiveLoadAllModelsEntry entries_08[];
} BattleArchiveLoadAllModelsBlock;

extern void battle_archive_load_entry_model(BattleArchiveLoadAllModelsEntry *entry, int mode);

int battle_archive_load_all_models(BattleArchiveLoadAllModelsBlock *block)
{
    BattleArchiveLoadAllModelsEntry *entry;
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
