typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct DeferredRegisterListNode {
    struct DeferredRegisterListNode *next_00;
    struct DeferredRegisterListNode *prev_04;
    void *address_08;
    f32 key_0C;
} DeferredRegisterListNode;

extern s32 draw_pass;
extern s32 deferred_arena_peak_used;
extern s16 deferred_nodes_peak;
extern s16 deferred_nodes_used;
extern u32 deferred_arena_used;
extern void *deferred_cursor;
extern DeferredRegisterListNode *deferred_node_pool;
extern void *deferred_arena_base;

extern u32 display_list_close_recording(void);

static inline DeferredRegisterListNode *find_slot(DeferredRegisterListNode *head, f32 key)
{
    DeferredRegisterListNode *after;
    DeferredRegisterListNode *next;
    DeferredRegisterListNode *node;

    if (head->key_0C < key) {
        after = head;
        do {
            next = after->next_00;
            if (next->next_00 != 0) {
                if (next->key_0C > key && key > after->key_0C) {
                    return after;
                }
            } else {
                return after;
            }
            after = next;
        } while (next != 0);
        return 0;
    } else {
        node = head;
        do {
            after = node->prev_04;
            if (after != 0) {
                if (node->key_0C > key && key > after->key_0C) {
                    return after;
                }
            } else {
                return node;
            }
            node = after;
        } while (after != 0);
        return 0;
    }
}

void deferred_register_list(s32 slot, f32 key)
{
    DeferredRegisterListNode *head;
    DeferredRegisterListNode *after;
    DeferredRegisterListNode *next;
    DeferredRegisterListNode *node;
    u32 size;
    u32 remainder;
    s32 unaligned;
    int total;

    unaligned = 0;
    size = display_list_close_recording();
    draw_pass = 1;
    if (size == 0) {
        return;
    }
    remainder = size & 0x1F;
    if (size <= 0x20 || remainder != 0) {
        unaligned = 1;
        size += remainder;
    }
    head = &deferred_node_pool[slot * 3 + 1];
    after = find_slot(head, key);
    if (after != 0) {
        node = &deferred_node_pool[deferred_nodes_used];
        next = after->next_00;
        after->next_00 = node;
        next->prev_04 = node;
        node->next_00 = next;
        node->prev_04 = after;
        node->key_0C = key;
        if (unaligned) {
            node->address_08 = 0;
        } else {
            node->address_08 = deferred_cursor;
        }
    }
    total = deferred_arena_used + size;
    deferred_arena_used = total;
    deferred_cursor = (char *)deferred_arena_base + total;
    deferred_nodes_used++;
    if (deferred_arena_peak_used < total) {
        deferred_arena_peak_used = total;
    }
    if (deferred_nodes_peak < deferred_nodes_used) {
        deferred_nodes_peak = deferred_nodes_used;
    }
}
