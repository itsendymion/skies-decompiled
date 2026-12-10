typedef unsigned char u8;
typedef signed int s32;

typedef struct Entry80167578 Entry80167578;

typedef struct EntryTable80167578 {
    s32 count;
    Entry80167578 *entries[1];
} EntryTable80167578;

typedef struct EntryOwner80167578 {
    u8 pad_000[0x14];
    EntryTable80167578 *table_014;
} EntryOwner80167578;

typedef struct Node80167578 {
    u8 pad_000[0x1C8];
    EntryOwner80167578 *owner_1C8;
    u8 pad_1CC[4];
    struct Node80167578 *next_1D0;
} Node80167578;

void *actor_chain_chunk_payload(Node80167578 *root, s32 index)
{
    Node80167578 *node;
    EntryTable80167578 *table;
    Entry80167578 *entry;

    table = root->owner_1C8->table_014;
    if (table->count > index) {
        table = (EntryTable80167578 *)((u8 *)table + index * 4);
        entry = table->entries[0];
    } else {
        entry = 0;
    }
    if (entry != 0) {
        return (u8 *)entry + 8;
    }

    for (node = root->next_1D0; node != 0; node = node->next_1D0) {
        table = node->owner_1C8->table_014;
        if (table->count > index) {
            table = (EntryTable80167578 *)((u8 *)table + index * 4);
            entry = table->entries[0];
        } else {
            entry = 0;
        }
        if (entry != 0) {
            return (u8 *)entry + 8;
        }
    }

    return 0;
}
