typedef int s32;

typedef struct Fn8006D7CCNode {
    s32 count;
    s32 pending;
    s32 field_8;
    struct Fn8006D7CCNode *prev;
    struct Fn8006D7CCNode *next;
} Fn8006D7CCNode;

extern Fn8006D7CCNode *battle_mld_references;
extern void arena_free_list0_clone(void *allocation);

void battle_mld_free_released(void) {
    Fn8006D7CCNode *node = battle_mld_references;

    if (node == 0) {
        return;
    }

    for (;;) {
        Fn8006D7CCNode *removed;

        if (node->pending == 0 && node->count > 0) {
            Fn8006D7CCNode *next = node->next;
            Fn8006D7CCNode *prev = node->prev;

            if (next != 0) {
                next->prev = prev;
            }
            if (prev != 0) {
                prev->next = next;
            }

            removed = node;
            node = prev;
            if (prev == 0) {
                if (removed != 0) {
                    arena_free_list0_clone(removed);
                }
                return;
            }
        } else {
            removed = 0;
        }

        if (node->next != 0) {
            node = node->next;
            if (removed != 0) {
                arena_free_list0_clone(removed);
            }
        } else {
            if (removed != 0) {
                arena_free_list0_clone(removed);
            }
            return;
        }
    }
}
