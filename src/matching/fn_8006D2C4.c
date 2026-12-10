typedef signed short s16;
typedef signed int s32;

typedef struct Fn8006D2C4Node {
    s32 count;
    s32 pending;
    char pad_8[8];
    struct Fn8006D2C4Node *next;
} Fn8006D2C4Node;

extern Fn8006D2C4Node *battle_mld_references;

s16 battle_resources_pending_total(s32 unused) {
    Fn8006D2C4Node *node = battle_mld_references;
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
