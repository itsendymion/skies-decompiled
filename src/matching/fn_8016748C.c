typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ActorChainFindTextureNameEntry {
    const char *name;
    u32 value_04;
    u32 value_08;
} ActorChainFindTextureNameEntry;

typedef struct ActorChainFindTextureNameTable {
    ActorChainFindTextureNameEntry *entries;
    u32 count;
} ActorChainFindTextureNameTable;

typedef struct ActorChainFindTextureNameNode {
    u8 pad_000[0x100];
    ActorChainFindTextureNameTable *table_100;
    u8 pad_104[0xCC];
    struct ActorChainFindTextureNameNode *next_1D0;
} ActorChainFindTextureNameNode;

extern unsigned int strlen(const char *string);
extern int fn_8025EF48(const char *left, const char *right, u32 count);

ActorChainFindTextureNameEntry *actor_chain_find_texture_name(ActorChainFindTextureNameNode *root, const char **key)
{
    u32 index;
    ActorChainFindTextureNameNode *node;
    ActorChainFindTextureNameEntry *entry;

    for (index = 0; index < root->table_100->count; index++) {
        entry = &root->table_100->entries[index];
        if (fn_8025EF48(entry->name, *key, strlen(entry->name)) == 0) {
            return entry;
        }
    }

    for (node = root->next_1D0; node != 0; node = node->next_1D0) {
        for (index = 0; index < node->table_100->count; index++) {
            entry = &node->table_100->entries[index];
            if (fn_8025EF48(entry->name, *key, strlen(entry->name)) == 0) {
                return entry;
            }
        }
    }

    return 0;
}
