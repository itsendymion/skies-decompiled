typedef signed char s8;
typedef unsigned int u32;

typedef struct ArenaAllocateNodeArenaNode {
    void *value_00;
    u32 size_04;
    char pad_08[4];
    int tag_0C;
    char pad_10[4];
    struct ArenaAllocateNodeArenaNode *previous_14;
    struct ArenaAllocateNodeArenaNode *next_18;
    char pad_1C;
    s8 state_1D[2];
    s8 allocator_1F;
} ArenaAllocateNodeArenaNode;

extern volatile int heap_current_index;
extern int arena_heap;
extern u32 arena_tracked_live_count;
extern int arena_fallback_heap_active;
extern int arena_fallback_taken;
extern u32 arena_byte_total;
__declspec(section ".sdata2") extern const char arena_allocated_mark[];

extern void *heap_allocate_zeroed(int allocator, u32 size);
extern void fn_8025F0DC(void *destination, const void *source, u32 count);

void *arena_allocate_node(ArenaAllocateNodeArenaNode **head, int tag, u32 count, u32 size) {
    ArenaAllocateNodeArenaNode *node;
    int retry_allocator;
    u32 allocation_size;
    ArenaAllocateNodeArenaNode *allocation;
    int saved_allocator;

    arena_tracked_live_count++;
    if (count != 0) {
        size *= count;
    }
    size = (size + 0x1F) & ~0x1F;

    saved_allocator = heap_current_index;
    if (arena_fallback_heap_active == 1) {
        heap_current_index = arena_heap;
    }

    allocation_size = size + 0x20;
    allocation = heap_allocate_zeroed(heap_current_index, allocation_size);
    if (allocation != 0) {
        node = allocation;
    } else {
        if (arena_fallback_heap_active == 1) {
            arena_fallback_heap_active = 0;
            allocation = heap_allocate_zeroed(heap_current_index, allocation_size);
            arena_fallback_heap_active = 1;
        } else {
            retry_allocator = heap_current_index;

            arena_fallback_heap_active = 1;
            heap_current_index = arena_heap;
            allocation = heap_allocate_zeroed(heap_current_index, allocation_size);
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

    node->tag_0C = tag;
    fn_8025F0DC(node->state_1D, arena_allocated_mark, 2);
    node->value_00 = (char *)node + 0x20;

    if (count != 0) {
        u32 *cursor = node->value_00;
        u32 blocks = size >> 5;
        u32 i;
        u32 j;

        for (i = 0; i < blocks; i++) {
            for (j = 0; j < 8; j++) {
                *cursor++ = 0;
            }
        }
    }

    if (*head != 0) {
        (*head)->previous_14 = node;
    }
    node->previous_14 = 0;
    node->next_18 = *head;
    *head = node;
    node->size_04 = size;
    arena_byte_total += size;

    if (arena_fallback_taken == 1) {
        arena_fallback_taken = 0;
    } else {
        node->allocator_1F = 0;
        if (arena_fallback_heap_active == 1) {
            node->allocator_1F = 1;
            heap_current_index = saved_allocator;
        }
    }

    return node->value_00;
}
