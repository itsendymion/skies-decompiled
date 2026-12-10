typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ResourceOffsetTable {
    u8* base;
    u32 count;
    u32* offsets;
} ResourceOffsetTable;

void* sprite_file_find_group(ResourceOffsetTable* table, u32 index) {
    return table->base + table->offsets[index];
}
