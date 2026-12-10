typedef signed int s32;
typedef unsigned int u32;

extern void *heap_allocate(s32 pool_index, u32 size);
extern void *memset(void *dest, int value, u32 size);

/* Allocates `size` bytes from heap `pool_index` and zero-fills them.
   Returns the block or null. */
void *heap_allocate_zeroed(s32 pool_index, u32 size) {
    void *allocation = heap_allocate(pool_index, size);

    if (allocation != 0) {
        memset(allocation, 0, size);
    }

    return allocation;
}
