typedef signed short s16;
typedef signed int s32;

typedef struct BattleResourcesPendingTotalNode {
    s32 count;
    s32 pending;
    char pad_8[8];
    struct BattleResourcesPendingTotalNode *next;
} BattleResourcesPendingTotalNode;

extern BattleResourcesPendingTotalNode *battle_mld_references;

s16 battle_resources_pending_total(s32 unused) {
    BattleResourcesPendingTotalNode *node = battle_mld_references;
    s16 total = 0;

    if (node == 0) {
        return 0;
    }

    do {
        if (node->count > 0) {
            total += node->pending;
        }
        node = node->next;
    } while (node != 0);

    return total;
}
