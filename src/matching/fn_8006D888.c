typedef int s32;

typedef struct BattleMldAllReleasedNode {
    s32 count;
    s32 pending;
    char pad_8[8];
    struct BattleMldAllReleasedNode *next;
} BattleMldAllReleasedNode;

extern BattleMldAllReleasedNode *battle_mld_references;

/* Returns 0 while any MLD reference node with a positive id still has a
   nonzero count, else 1. */
int battle_mld_all_released(void) {
    BattleMldAllReleasedNode *node = battle_mld_references;

    if (node == 0) {
        return 0;
    }

    for (;;) {
        BattleMldAllReleasedNode *next;

        if (node->pending != 0 && node->count > 0) {
            return 0;
        }

        next = node->next;
        if (next == 0) {
            break;
        }
        node = next;
    }

    return 1;
}
