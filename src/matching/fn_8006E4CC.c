typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleArchiveLoadNextRunEntry {
    u32 field_00;
    void *data_04;
    u32 field_08;
    u32 field_0C;
} BattleArchiveLoadNextRunEntry;

typedef struct BattleArchiveLoadNextRunBlock {
    u32 field_00;
    s16 count_04;
    s16 field_06;
    BattleArchiveLoadNextRunEntry entries_08[];
} BattleArchiveLoadNextRunBlock;

extern void battle_archive_load_entry_model(BattleArchiveLoadNextRunEntry *entry, s8 mode);
extern u32 *arena_allocate_or_resize_list0(void *value, u32 size);

s32 battle_archive_load_next_run(BattleArchiveLoadNextRunBlock *block, s16 *loaded, s32 keep, u32 **result)
{
    u32 base;
    BattleArchiveLoadNextRunEntry *entries;
    s16 last;
    s16 index;
    s16 stop;

    entries = (BattleArchiveLoadNextRunEntry *)((u32)block + 8);
    base = (u32)block;
    last = block->count_04 - *loaded;
    last--;
    if (last < 0) {
        last = 0;
    }
    stop = last - keep;
    if (stop < 0) {
        stop = 0;
    }
    for (index = last; index >= stop; index--) {
        entries[index].data_04 = (void *)((u32)entries[index].data_04 + (u32)base);
        battle_archive_load_entry_model(&entries[index], 0);
        (*loaded)++;
        /* Retail refreshes both pointers from callee-saved copies after the
           call (mr r4,r30; mr r6,r31): the source re-derives them here. */
        entries = (BattleArchiveLoadNextRunEntry *)((u32)block + 8);
        base = (u32)block;
    }
    *result = arena_allocate_or_resize_list0(block, (u32)entries[stop].data_04 - (u32)block);
    if (stop != 0) {
        return 1;
    }
    return 0;
}
