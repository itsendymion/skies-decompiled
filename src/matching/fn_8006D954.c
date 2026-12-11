typedef int s32;

typedef struct BattleMldAddReferenceNode {
    s32 count;
    s32 pending;
    char pad_8[4];
    struct BattleMldAddReferenceNode *prev;
    struct BattleMldAddReferenceNode *next;
} BattleMldAddReferenceNode;

extern BattleMldAddReferenceNode *battle_mld_references;

void *arena_allocate_tracked(int size);
void *memset(void *dest, int value, unsigned long count);

/* Adds one reference to MLD file id `count`, appending a new 0x14-byte node
   when the id is not listed. Returns the new count; id 0 returns 0. */
int battle_mld_add_reference(s32 count) {
    BattleMldAddReferenceNode *node = battle_mld_references;

    if (count == 0) {
        return 0;
    }

    for (;;) {
        if (node->count == count) {
            node->pending += 1;
            return node->pending;
        }

        if (node->next != 0) {
            node = node->next;
            continue;
        }

        {
            BattleMldAddReferenceNode *prev = node;

            node->next = arena_allocate_tracked(0x14);
            node = node->next;
            memset(node, 0, 0x14);
            node->prev = prev;
            node->count = count;
            node->pending = 1;
        }
        return 1;
    }
}
