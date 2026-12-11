typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleResourcesFinishCleanupNode {
    s32 count;
    s32 pending;
    u8 pad_08[8];
    struct BattleResourcesFinishCleanupNode *next;
} BattleResourcesFinishCleanupNode;

typedef struct BattleResourcesFinishCleanupEntry {
    u8 pad_00[8];
    void *payload;
    char name[0x20];
    void *auxiliary;
    u8 pad_30[8];
    struct BattleResourcesFinishCleanupEntry *next;
} BattleResourcesFinishCleanupEntry;

extern BattleResourcesFinishCleanupNode *battle_mld_references;
extern BattleResourcesFinishCleanupEntry *battle_loaded_resources;

extern void battle_resource_id_format_name(s32 identifier, char *destination);
extern int fn_8025EF88(const char *left, const char *right);
extern void battle_resource_node_destroy(BattleResourcesFinishCleanupEntry *entry, s32 destroyChildren);
extern void battle_mld_free_released(void);
extern void arena_free_list0_clone(void *allocation);

static inline s32 fn_8006D524_all_clear(void)
{
    BattleResourcesFinishCleanupNode *node = battle_mld_references;

    if (node == 0) {
        return 0;
    }
    for (;;) {
        BattleResourcesFinishCleanupNode *next;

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

static inline BattleResourcesFinishCleanupEntry *fn_8006D524_find(const char *name)
{
    BattleResourcesFinishCleanupEntry *entry = battle_loaded_resources;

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

s32 battle_resources_finish_cleanup(void)
{
    BattleResourcesFinishCleanupNode *node;
    s32 identifier;
    s32 hundreds;
    s32 keep;

    node = battle_mld_references;
    if (node == 0) {
        return 1;
    }
    if (fn_8006D524_all_clear() == 0) {
        return 0;
    }
    for (;;) {
        BattleResourcesFinishCleanupNode *next;

        if (node->pending == 0 && node->count > 0) {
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
                char name[0x20];
                BattleResourcesFinishCleanupEntry *entry;

                battle_resource_id_format_name(identifier, name);
                entry = fn_8006D524_find(name);
                if (entry != 0) {
                    battle_resource_node_destroy(entry, 1);
                }
            } else {
                char name[0x20];
                BattleResourcesFinishCleanupEntry *entry;

                battle_resource_id_format_name(identifier, name);
                entry = fn_8006D524_find(name);
                if (entry != 0 && entry->auxiliary != 0) {
                    arena_free_list0_clone(entry->auxiliary);
                    entry->auxiliary = 0;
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
    return 1;
}
