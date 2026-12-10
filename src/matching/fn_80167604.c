typedef unsigned char u8;
typedef signed int s32;

typedef struct Entry80167604 {
    void *value_000;
} Entry80167604;

typedef struct EntryTable80167604 {
    s32 count;
    Entry80167604 *entries[1];
} EntryTable80167604;

typedef struct EntryOwner80167604 {
    u8 pad_000[0x14];
    EntryTable80167604 *table_014;
} EntryOwner80167604;

typedef struct Node80167604 {
    u8 pad_000[0x1C8];
    EntryOwner80167604 *owner_1C8;
    u8 pad_1CC[4];
    struct Node80167604 *next_1D0;
} Node80167604;

void *actor_chain_chunk_first_word(Node80167604 *root, s32 index)
{
    Node80167604 *node;
    EntryTable80167604 *table;
    Entry80167604 *entry;

    table = root->owner_1C8->table_014;
    if (table->count > index) {
        table = (EntryTable80167604 *)((u8 *)table + index * 4);
        entry = table->entries[0];
    } else {
        entry = 0;
    }
    if (entry != 0) {
        return entry->value_000;
    }

    for (node = root->next_1D0; node != 0; node = node->next_1D0) {
        table = node->owner_1C8->table_014;
        if (table->count > index) {
            table = (EntryTable80167604 *)((u8 *)table + index * 4);
            entry = table->entries[0];
        } else {
            entry = 0;
        }
        if (entry != 0) {
            return entry->value_000;
        }
    }

    return 0;
}
