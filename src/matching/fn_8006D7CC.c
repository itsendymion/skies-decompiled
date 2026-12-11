typedef int s32;

typedef struct BattleMldFreeReleasedNode {
    s32 count;
    s32 pending;
    s32 field_8;
    struct BattleMldFreeReleasedNode *prev;
    struct BattleMldFreeReleasedNode *next;
} BattleMldFreeReleasedNode;

extern BattleMldFreeReleasedNode *battle_mld_references;
extern void arena_free_list0_clone(void *allocation);

void battle_mld_free_released(void) {
    BattleMldFreeReleasedNode *node = battle_mld_references;

    if (node == 0) {
        return;
    }

    for (;;) {
        BattleMldFreeReleasedNode *removed;

        if (node->pending == 0 && node->count > 0) {
            BattleMldFreeReleasedNode *next = node->next;
            BattleMldFreeReleasedNode *prev = node->prev;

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
