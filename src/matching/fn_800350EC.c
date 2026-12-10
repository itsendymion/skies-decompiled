typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn800350ECEntry {
    u32 words[3];
} Fn800350ECEntry;

typedef struct Fn800350ECTable {
    Fn800350ECEntry *entries;
    u32 count;
} Fn800350ECTable;

void battle_texture_list_copy_entry(Fn800350ECTable *dst, u16 dst_index,
                 Fn800350ECTable *src, u16 src_index) {
    if (dst_index >= dst->count) {
        return;
    }
    if (src_index >= src->count) {
        return;
    }
    dst->entries[dst_index] = src->entries[src_index];
}
