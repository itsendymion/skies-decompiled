typedef signed char s8;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ArenaFindOrAllocateStageBlockNode {
    void *data_00;
    u32 size_04;
    char pad_08[0x04];
    u32 key_0C;
    char pad_10[0x08];
    struct ArenaFindOrAllocateStageBlockNode *next_18;
} ArenaFindOrAllocateStageBlockNode;

extern ArenaFindOrAllocateStageBlockNode *arena_list_heads[3];
extern s32 stage_block_found;
extern char stage_block_key_message[];
extern char arena_find_or_allocate_stage_block_message[];

extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_node(ArenaFindOrAllocateStageBlockNode **slot, u32 key, s32 flags, s32 size);

static inline ArenaFindOrAllocateStageBlockNode *find_node(ArenaFindOrAllocateStageBlockNode *head, u32 key)
{
    ArenaFindOrAllocateStageBlockNode *node = head;

    if (key + 0x10000 == 0xFFFF) {
        debug_print_compiled_out(stage_block_key_message);
    }
    if (node != 0) {
        do {
            if (key == node->key_0C) {
                return node;
            }
            node = node->next_18;
        } while (node != 0);
    }
    return 0;
}

void *arena_find_or_allocate_stage_block(u16 kind, s8 letter, u16 index, s32 size)
{
    ArenaFindOrAllocateStageBlockNode **slot;
    ArenaFindOrAllocateStageBlockNode *node;
    u32 key;
    void *data;

    if (size == 0) {
        size = 0x20;
    }
    key = ((u32)kind << 21) | (((letter - 'a') & 0x1F) << 16) | index;
    slot = &arena_list_heads[1];
    node = find_node(*slot, key);
    if (node != 0) {
        data = node->data_00;
        if (((size + 0x1F) & ~0x1F) != node->size_04) {
            debug_print_compiled_out(arena_find_or_allocate_stage_block_message, (u32)kind, letter, index);
            data = 0;
        }
        stage_block_found = 1;
        return data;
    }
    stage_block_found = 0;
    data = arena_allocate_node(slot, key, 0, size);
    *(s32 *)((char *)data - 0x10) = 1;
    return data;
}
