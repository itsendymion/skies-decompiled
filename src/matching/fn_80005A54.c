typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct HeapShrinkAllocationBlock {
    u8 pad0[0x8];
    s32 size;
    u8 padC[0x14];
} HeapShrinkAllocationBlock;

typedef struct HeapShrinkAllocationPool {
    u8 pad0[0x4];
    void* free_list;
    u8 pad8[0x4];
} HeapShrinkAllocationPool;

extern HeapShrinkAllocationPool* heap_descriptors;
extern void* heap_insert_free_cell(void* free_list, void *cell);

void* heap_shrink_allocation(s32 pool_index, void* allocation, s32 size) {
    HeapShrinkAllocationPool* pool = &heap_descriptors[pool_index];
    s32 aligned_size = (size + 0x3F) & ~0x1F;
    HeapShrinkAllocationBlock* block = (HeapShrinkAllocationBlock*)((u8*)allocation - 0x20);
    s32 remainder = block->size - aligned_size;

    if (remainder < 0) {
        return 0;
    }

    if ((u32)remainder < 0x60) {
        return allocation;
    }

    block->size = aligned_size;
    allocation = (u8*)block + aligned_size;
    ((HeapShrinkAllocationBlock*)allocation)->size = remainder;
    pool->free_list = heap_insert_free_cell(pool->free_list, allocation);

    return &block[1];
}
