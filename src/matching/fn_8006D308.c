typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleResourcesSweepPendingNode {
    s32 count;
    s32 pending;
    u8 pad_08[8];
    struct BattleResourcesSweepPendingNode *next;
} BattleResourcesSweepPendingNode;

typedef struct BattleResourcesSweepPendingEntry {
    u8 pad_00[8];
    void *payload;
    char name[0x2C];
    struct BattleResourcesSweepPendingEntry *next;
} BattleResourcesSweepPendingEntry;

extern BattleResourcesSweepPendingNode *battle_mld_references;
extern BattleResourcesSweepPendingEntry *battle_loaded_resources;

extern void battle_resource_id_format_name(s32 identifier, char *destination);
extern int fn_8025EF88(const char *left, const char *right);
extern void battle_resource_node_destroy(BattleResourcesSweepPendingEntry *entry, s32 destroyChildren);
extern void battle_mld_free_released(void);

static inline s32 fn_8006D308_all_clear(void)
{
    BattleResourcesSweepPendingNode *node = battle_mld_references;

    if (node == 0) {
        return 0;
    }
    for (;;) {
        BattleResourcesSweepPendingNode *next;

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

static inline BattleResourcesSweepPendingEntry *fn_8006D308_find(const char *name)
{
    BattleResourcesSweepPendingEntry *entry = battle_loaded_resources;

    if (entry->payload == 0) {
        return 0;
    }
    for (;;) {
        if (entry->payload != 0 && fn_8025EF88(name, entry->name) == 0) {
            return entry;
        }
        if (entry->next != 0) {
            entry = entry->next;
        } else {
            return 0;
        }
    }
}

void battle_resources_sweep_pending(void)
{
    BattleResourcesSweepPendingEntry *entry;
    BattleResourcesSweepPendingNode *node;
    char name[0x20];
    s32 identifier;
    s32 hundreds;
    s32 keep;

    node = battle_mld_references;
    if (node == 0) {
        return;
    }
    if (fn_8006D308_all_clear() == 0) {
        return;
    }
    for (;;) {
        BattleResourcesSweepPendingNode *next;

        if (node->pending == 0 && node->count > 0) {
            battle_resource_id_format_name(node->count, name);
            entry = fn_8006D308_find(name);
            if (entry != 0) {
                identifier = node->count;
                hundreds = identifier / 100;
                switch (hundreds) {
                case 0:
                case 1:
                case 5:
                case 1002:
                    keep = 1;
                    break;
                default:
                    switch (identifier / 100000) {
                    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
                    case 13: case 14:
                    case 17: case 18:
                    case 21: case 22:
                    case 50: case 51:
                    case 99:
                        keep = 1;
                        break;
                    default:
                        switch (hundreds) {
                        case 23034:
                            keep = 1;
                            break;
                        default:
                            keep = 0;
                            break;
                        }
                        break;
                    }
                    break;
                }
                if (keep == 0) {
                    battle_resource_node_destroy(entry, 1);
                }
            }
        }
        next = node->next;
        if (next == 0) {
            break;
        }
        node = next;
    }
    battle_mld_free_released();
}
