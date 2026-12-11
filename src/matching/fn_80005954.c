typedef signed int s32;
typedef unsigned char u8;

typedef struct HeapDestroySlot {
    s32 value;
    u8 pad4[0x8];
} HeapDestroySlot;

extern HeapDestroySlot* heap_descriptors;

/* Marks game heap descriptor `pool_index` as free (size -1), the slot
   marker heap_create searches for; cf. Dolphin OSDestroyHeap. */
void heap_destroy(s32 pool_index) {
    heap_descriptors[pool_index].value = -1;
}
