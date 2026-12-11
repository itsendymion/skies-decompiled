typedef struct DeferredReplaySortedNode {
    void *field_00;
    struct DeferredReplaySortedNode *next_04;
    void *resource_08;
} DeferredReplaySortedNode;

extern int deferred_arena_exists;
extern int main_mode;
extern int reset_in_progress;
extern DeferredReplaySortedNode *deferred_list_heads[10];

extern void fog_turn_off_twin(void);
extern void fade_layer_apply_fog(void);
extern void deferred_replay_field_lists(void);
extern void boot_set_depth_state_and_quad(void);
extern void fn_8024DE18(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void display_list_play_block(void *arg0);

/* Calls (draws) each recorded display list of one category and clears it; display_list_play_block does not free. */
#define RELEASE_LIST(slot)                     \
    node = deferred_list_heads[(slot)];               \
    while (node != 0) {                        \
        if (node->resource_08 != 0) {          \
            fn_8024DE18();                     \
            display_list_play_block(node->resource_08);    \
            node->resource_08 = 0;             \
        }                                      \
        node = node->next_04;                  \
    }

/*
 * Replays the depth-sorted deferred display lists once per frame. Each
 * category list is walked far to near and every recorded list is called
 * (display_list_play_block) and cleared. Order: 1, scene lists (deferred_replay_field_lists), 0, 3,
 * 4, 5, 2, 6, 7, 8, then 9 with a screen-quad setup before each list.
 */
void deferred_replay_sorted(void) {
    DeferredReplaySortedNode *node;

    /* arena allocated and not aborting */
    if (deferred_arena_exists != 0 && reset_in_progress == 0) {
        if (main_mode == 6) {
            fade_layer_apply_fog();
        }

        light_bank1_to_view_space();
        light_bank2_to_view_space();
        RELEASE_LIST(1);

        if (main_mode == 6) {
            fog_turn_off_twin();
        }

        deferred_replay_field_lists();

        if (main_mode == 6) {
            fade_layer_apply_fog();
        }

        RELEASE_LIST(0);
        RELEASE_LIST(3);
        RELEASE_LIST(4);
        RELEASE_LIST(5);
        RELEASE_LIST(2);
        RELEASE_LIST(6);
        RELEASE_LIST(7);
        RELEASE_LIST(8);

        /* category 9: boot_set_depth_state_and_quad GX setup before every list */
        node = deferred_list_heads[9];
        while (node != 0) {
            if (node->resource_08 != 0) {
                boot_set_depth_state_and_quad();
                fn_8024DE18();
                display_list_play_block(node->resource_08);
                node->resource_08 = 0;
            }
            node = node->next_04;
        }

        if (main_mode == 6) {
            fog_turn_off_twin();
        }
    }
}
