typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleTextureListCopyEntryEntry {
    u32 words[3];
} BattleTextureListCopyEntryEntry;

typedef struct BattleTextureListCopyEntryTable {
    BattleTextureListCopyEntryEntry *entries;
    u32 count;
} BattleTextureListCopyEntryTable;

void battle_texture_list_copy_entry(BattleTextureListCopyEntryTable *dst, u16 dst_index,
                 BattleTextureListCopyEntryTable *src, u16 src_index) {
    if (dst_index >= dst->count) {
        return;
    }
    if (src_index >= src->count) {
        return;
    }
    dst->entries[dst_index] = src->entries[src_index];
}
