typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8016748CEntry {
    const char *name;
    u32 value_04;
    u32 value_08;
} Fn8016748CEntry;

typedef struct Fn8016748CTable {
    Fn8016748CEntry *entries;
    u32 count;
} Fn8016748CTable;

typedef struct Fn8016748CNode {
    u8 pad_000[0x100];
    Fn8016748CTable *table_100;
    u8 pad_104[0xCC];
    struct Fn8016748CNode *next_1D0;
} Fn8016748CNode;

extern unsigned int strlen(const char *string);
extern int fn_8025EF48(const char *left, const char *right, u32 count);

Fn8016748CEntry *actor_chain_find_texture_name(Fn8016748CNode *root, const char **key)
{
    u32 index;
    Fn8016748CNode *node;
    Fn8016748CEntry *entry;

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
