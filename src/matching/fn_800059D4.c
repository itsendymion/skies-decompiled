typedef signed int s32;
typedef unsigned int u32;

typedef struct HeapDescriptor {
    s32 size;
    void *free;
    void *allocated;
} HeapDescriptor;

extern s32 heap_current_index;
extern u32 heap_arena_end_retail;
extern u32 heap_arena_start_retail;
extern s32 heap_descriptor_count;
extern HeapDescriptor *heap_descriptors;

void *heap_init_descriptors(void *arenaStart, void *arenaEnd, s32 heapCount)
{
    u32 arraySize;
    s32 index;
    HeapDescriptor *heap;

    arraySize = heapCount * sizeof(HeapDescriptor);
    heap_descriptors = arenaStart;
    heap_descriptor_count = heapCount;

    for (index = 0; index < heap_descriptor_count; index++) {
        heap = &heap_descriptors[index];
        heap->size = -1;
        heap->free = heap->allocated = 0;
    }

    heap_current_index = -1;
    arenaStart = (void *)((u32)((char *)heap_descriptors + arraySize));
    arenaStart = (void *)(((u32)arenaStart + 0x1F) & ~0x1F);
    heap_arena_start_retail = (u32)arenaStart;
    heap_arena_end_retail = (u32)arenaEnd & ~0x1F;
    return arenaStart;
}
