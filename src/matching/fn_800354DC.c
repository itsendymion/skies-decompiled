typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleTextureListSelectClampedEntryTable {
    void *entries_00;
    u32 count_04;
} BattleTextureListSelectClampedEntryTable;

extern int render_texture_bind_current_list(int index);

void battle_texture_list_select_clamped(BattleTextureListSelectClampedEntryTable *table, s16 index) {
    if (table->count_04 <= (u16)index) {
        index = table->count_04 - 1;
    }
    render_texture_bind_current_list(index);
}
