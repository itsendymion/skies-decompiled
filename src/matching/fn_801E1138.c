typedef signed char s8;
typedef unsigned int u32;

typedef struct ArenaResizeTrackedArenaNode {
    void *value_00;
    u32 size_04;
    char pad_08[8];
    u32 field_10;
    struct ArenaResizeTrackedArenaNode *previous_14;
    struct ArenaResizeTrackedArenaNode *next_18;
    char pad_1C;
    s8 state_1D[2];
    unsigned char allocator_1F;
} ArenaResizeTrackedArenaNode;

/* Recovered volatile qualifier. */
extern volatile int heap_current_index;
extern int arena_heap;
extern int arena_fallback_heap_active;
extern int arena_fallback_taken;
extern u32 arena_byte_total;
__declspec(section ".sdata2") extern const char arena_allocated_mark[];
__declspec(section ".sdata2") extern const char arena_resized_mark[];

extern void *heap_shrink_allocation(int allocator, void *allocation, u32 size);
extern void *heap_allocate_zeroed(int allocator, u32 size);
extern void heap_free(int allocator, void *allocation);
extern void fn_8025F0DC(void *destination, const void *source, u32 count);
extern void block_copy_32_byte_blocks(void *destination, const void *source, u32 blocks);

static inline int current_heap(void) {
    return heap_current_index;
}

void *arena_resize_tracked(ArenaResizeTrackedArenaNode **head, void *value, u32 size, int mode) {
    int fresh_allocator;
    int saved_allocator;
    int retry_allocator;
    ArenaResizeTrackedArenaNode *allocation;
    u32 allocation_size;
    ArenaResizeTrackedArenaNode *node;
    ArenaResizeTrackedArenaNode *old;
    int moved;
    u32 aligned;
    u32 copy_size;

    if (value == 0) {
        return 0;
    }
    old = (ArenaResizeTrackedArenaNode *)((char *)value - 0x20);
    aligned = (size + 0x1F) & ~0x1FU;
    if (aligned == old->size_04) {
        return value;
    }
    arena_byte_total += aligned - old->size_04;

    saved_allocator = heap_current_index;
    if ((int)old->allocator_1F == 1) {
        heap_current_index = arena_heap;
    }
    allocation_size = aligned + 0x20;
    node = heap_shrink_allocation(current_heap(), old, allocation_size);
    if (node != 0) {
        heap_current_index = saved_allocator;
        moved = 0;
    } else {
        heap_current_index = saved_allocator;
        fresh_allocator = heap_current_index;
        if (arena_fallback_heap_active == 1) {
            heap_current_index = arena_heap;
        }
        moved = 1;
        allocation = heap_allocate_zeroed(current_heap(), allocation_size);
        if (allocation != 0) {
            node = allocation;
        } else {
            if (arena_fallback_heap_active == 1) {
                arena_fallback_heap_active = 0;
                allocation = heap_allocate_zeroed(current_heap(), allocation_size);
                arena_fallback_heap_active = 1;
            } else {
                retry_allocator = heap_current_index;
                arena_fallback_heap_active = 1;
                heap_current_index = arena_heap;
                allocation = heap_allocate_zeroed(current_heap(), allocation_size);
                if (arena_fallback_taken != 1) {
                    allocation->allocator_1F = 0;
                    if (arena_fallback_heap_active == 1) {
                        allocation->allocator_1F = 1;
                        heap_current_index = retry_allocator;
                    }
                }
                arena_fallback_heap_active = 0;
                arena_fallback_taken = 1;
            }
            node = allocation;
        }
        fn_8025F0DC(node->state_1D, arena_allocated_mark, 3);
        if (arena_fallback_taken == 1) {
            arena_fallback_taken = 0;
        } else {
            node->allocator_1F = 0;
            if (arena_fallback_heap_active == 1) {
                node->allocator_1F = 1;
                heap_current_index = fresh_allocator;
            }
        }
    }

    if (old->previous_14 != 0) {
        old->previous_14->next_18 = node;
    } else {
        *head = node;
    }
    if (old->next_18 != 0) {
        old->next_18->previous_14 = node;
    }
    node->previous_14 = old->previous_14;
    node->next_18 = old->next_18;
    node->value_00 = (char *)node + 0x20;
    node->size_04 = aligned;
    node->field_10 = old->field_10;
    if (!moved) {
        return node->value_00;
    }

    copy_size = old->size_04;
    if (node->size_04 < copy_size) {
        copy_size = node->size_04;
    }
    block_copy_32_byte_blocks(node->value_00, old->value_00, (copy_size + 0x1F) >> 5);
    saved_allocator = heap_current_index;
    if ((int)old->allocator_1F == 1) {
        heap_current_index = arena_heap;
    }
    fn_8025F0DC(old->state_1D, arena_resized_mark, 2);
    heap_free(current_heap(), old);
    heap_current_index = saved_allocator;
    return node->value_00;
}
