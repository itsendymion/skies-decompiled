typedef unsigned int u32;
typedef signed int s32;

typedef struct Fn802978F4Entry {
    u32 field_00;
    u32 flags;
    void *record;
} Fn802978F4Entry;

typedef struct Fn802978F4Table {
    Fn802978F4Entry *entries;
    u32 count;
} Fn802978F4Table;

extern s32 texture_cache_error[];
extern s32 render_texture_release_record(void *record);

s32 render_texture_release_list(Fn802978F4Table *table) {
    u32 i;
    s32 result = 1;

    for (i = 0; i < table->count; i++) {
        if ((table->entries[i].flags & 0x00200000) != 0) {
            if (render_texture_release_record(table->entries[i].record) < 0) {
                if (result != -1) {
                    result = -1;
                    texture_cache_error[0] = i;
                }
            }
            table->entries[i].flags &= ~0x00200000U;
            table->entries[i].record = 0;
        }
    }
    return result;
}
