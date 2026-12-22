typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

typedef struct ArenaFreeTrackedArenaNode {
    char pad_00[4];
    u32 size_04;
    char pad_08[0x0C];
    struct ArenaFreeTrackedArenaNode *previous_14;
    struct ArenaFreeTrackedArenaNode *next_18;
    u8 pad_1C;
    s8 state_1D;
    char marker_1E[1];
    s8 allocator_1F;
} ArenaFreeTrackedArenaNode;

extern int heap_current_index;
extern int arena_heap;
extern u32 arena_tracked_live_count;
extern void *arena_last_freed_payload;
extern u32 arena_byte_total;
__declspec(section ".sdata2") extern const char arena_live_marker[];
__declspec(section ".sdata2") extern const char arena_freed_mark[];
extern char arena_free_tracked_message[];

extern int words_blocks_equal(const char *left, const char *right, u32 count);
extern void debug_print_compiled_out(const char *format, ...);
extern void fn_8025F0DC(void *destination, const void *source, u32 count);
extern void heap_free(int heap_index, void *value);

void arena_free_tracked(ArenaFreeTrackedArenaNode **head, void *value) {
    ArenaFreeTrackedArenaNode *node;
    int saved_allocator;

    arena_last_freed_payload = value;
    arena_tracked_live_count--;
    if (value == 0) {
        return;
    }

    node = (ArenaFreeTrackedArenaNode *)((char *)value - 0x20);
    if (words_blocks_equal(node->marker_1E, arena_live_marker, 1) != 1) {
        debug_print_compiled_out(arena_free_tracked_message);
    }

    if (node->state_1D != 'M' && node->state_1D != 'R') {
        return;
    }

    if (node->previous_14 == 0) {
        *head = node->next_18;
        if (node->next_18 != 0) {
            node->next_18->previous_14 = 0;
        }
    } else {
        node->previous_14->next_18 = node->next_18;
    }
    if (node->next_18 != 0) {
        node->next_18->previous_14 = node->previous_14;
    }

    arena_byte_total -= node->size_04;
    saved_allocator = heap_current_index;
    if (node->allocator_1F == 1) {
        heap_current_index = arena_heap;
    }
    fn_8025F0DC(&node->state_1D, arena_freed_mark, 2);
    heap_free(heap_current_index, node);
    heap_current_index = saved_allocator;
}
