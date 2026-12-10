typedef int s32;

typedef struct Fn8006D888Node {
    s32 count;
    s32 pending;
    char pad_8[8];
    struct Fn8006D888Node *next;
} Fn8006D888Node;

extern Fn8006D888Node *battle_mld_references;

/* Returns 0 while any MLD reference node with a positive id still has a
   nonzero count, else 1. */
int battle_mld_all_released(void) {
    Fn8006D888Node *node = battle_mld_references;

    if (node == 0) {
        return 0;
    }

    for (;;) {
        Fn8006D888Node *next;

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
