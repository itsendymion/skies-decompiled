typedef signed short s16;
typedef signed int s32;

typedef struct BattleResourcesReadySlot {
    s32 count;
    void *payload;
    char pad_8[0x14];
} BattleResourcesReadySlot;

typedef struct BattleResourcesReadyNode {
    s32 count;
    s32 pending;
    char pad_8[8];
    struct BattleResourcesReadyNode *next;
} BattleResourcesReadyNode;

extern BattleResourcesReadySlot *battle_resource_registry;
extern BattleResourcesReadyNode *battle_mld_references;

extern s16 battle_slot_activity_mode(s16 index);
extern s16 battle_resources_pending_total(s32 arg0);

static inline s16 find_pending(BattleResourcesReadyNode *node, s32 count) {
    if (node == 0) {
        return 0;
    }

    do {
        if (node->count == count) {
            return node->pending;
        }
        node = node->next;
    } while (node != 0);

    return 0;
}

s32 battle_resources_ready(void) {
    BattleResourcesReadySlot *slot;
    s16 i;

    if ((slot = battle_resource_registry) == 0) {
        return 1;
    }

    for (;;) {
        s32 count = slot->count;

        if (count <= 0) {
            break;
        }
        if (slot->payload == 0) {
            goto payload_missing;
        }
        if (find_pending(battle_mld_references, count) != 0) {
            return 0;
        }
        goto next_slot;

payload_missing:
        return 0;

next_slot:
        slot++;
    }

    if (battle_resources_pending_total(1) != 0) {
        return 0;
    }

    for (i = 0; i < 12; i++) {
        if (battle_slot_activity_mode(i) == 3) {
            return 0;
        }
    }

    return 1;
}
