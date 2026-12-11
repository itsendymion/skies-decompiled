typedef signed int s32;
typedef unsigned int u32;

typedef struct HeapCreateSlot {
    s32 size;
    void* block;
    s32 free_list;
} HeapCreateSlot;

extern s32 heap_descriptor_count;
extern HeapCreateSlot* heap_descriptors;

/* Creates a heap over [start, end) rounded inward to 32 bytes in the first
   free descriptor (size < 0): one free cell spanning the range. Returns
   the slot index or -1; cf. Dolphin OSCreateHeap. */
s32 heap_create(void* start, void* end) {
    HeapCreateSlot* slot = heap_descriptors;
    s32 count = heap_descriptor_count;
    u32 aligned_start = ((u32)start + 0x1F) & ~0x1F;
    u32 aligned_end = (u32)end & ~0x1F;
    s32 i;

    for (i = 0; i < count; slot++, i++) {
        if (slot->size < 0) {
            slot->size = aligned_end - aligned_start;
            /* Cell header: prev, next, size. */
            *(s32*)aligned_start = 0;
            *(s32*)(aligned_start + 4) = 0;
            *(s32*)(aligned_start + 8) = slot->size;
            /* +0x4 is the free list head, +0x8 the allocated list (OSAlloc layout). */
            slot->block = (void*)aligned_start;
            slot->free_list = 0;
            return i;
        }
    }

    return -1;
}
