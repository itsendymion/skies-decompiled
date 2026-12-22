typedef struct DeferredResetArenaEntry {
    void *field_00;
    void *field_04;
    int field_08;
    float field_0C;
    void *field_10;
    void *field_14;
    int field_18;
    float field_1C;
    void *field_20;
    void *field_24;
    int field_28;
    float field_2C;
} DeferredResetArenaEntry;

extern int deferred_depth_key_mode;
extern int deferred_list_recorded;
extern unsigned int deferred_category_count;
extern short deferred_nodes_used;
extern void *deferred_arena_used;
extern void *deferred_cursor;
extern void *deferred_node_pool;
extern void *deferred_arena_base;
extern DeferredResetArenaEntry *deferred_list_heads[10];
extern const float lbl_8034BD18;
extern const float lbl_8034BD4C;
extern const float lbl_8034BD50;
extern char deferred_debug_text;

extern void *memset(void *dest, int value, unsigned int size);
extern void deferred_forget_model_lists(void);
extern int debug_text_print_formatted(int arg0, char *arg1, ...);

void deferred_reset_arena(void) {
    unsigned int i;
    void *arena;
    void *initial_cursor;
    void *zero;

    arena = deferred_node_pool;
    initial_cursor = deferred_arena_base;
    deferred_cursor = initial_cursor;
    zero = 0;
    deferred_arena_used = zero;
    memset(arena, 0, 0x4000);
    deferred_nodes_used = 0;

    for (i = 0; i < deferred_category_count; i++) {
        deferred_list_heads[i] = (DeferredResetArenaEntry *)((char *)deferred_node_pool + (deferred_nodes_used << 4));
        deferred_list_heads[i]->field_08 = 0;
        deferred_list_heads[i]->field_00 = 0;
        deferred_list_heads[i]->field_04 = (char *)deferred_list_heads[i] + 0x10;
        deferred_list_heads[i]->field_0C = lbl_8034BD4C;
        deferred_list_heads[i]->field_18 = 0;
        deferred_list_heads[i]->field_10 = deferred_list_heads[i];
        deferred_list_heads[i]->field_14 = (char *)deferred_list_heads[i] + 0x20;
        deferred_list_heads[i]->field_1C = lbl_8034BD50;
        deferred_list_heads[i]->field_28 = 0;
        deferred_list_heads[i]->field_20 = (char *)deferred_list_heads[i] + 0x10;
        deferred_list_heads[i]->field_24 = 0;
        deferred_list_heads[i]->field_2C = lbl_8034BD18;
        deferred_nodes_used += 3;
    }

    deferred_depth_key_mode = 0;
    deferred_list_recorded = 0;
    deferred_forget_model_lists();
    debug_text_print_formatted(0x2D, &deferred_debug_text);
}
