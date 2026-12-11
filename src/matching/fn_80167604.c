typedef unsigned char u8;
typedef signed int s32;

typedef struct ActorChainChunkFirstWordEntry {
    void *value_000;
} ActorChainChunkFirstWordEntry;

typedef struct ActorChainChunkFirstWordEntryTable {
    s32 count;
    ActorChainChunkFirstWordEntry *entries[1];
} ActorChainChunkFirstWordEntryTable;

typedef struct ActorChainChunkFirstWordEntryOwner {
    u8 pad_000[0x14];
    ActorChainChunkFirstWordEntryTable *table_014;
} ActorChainChunkFirstWordEntryOwner;

typedef struct ActorChainChunkFirstWordNode {
    u8 pad_000[0x1C8];
    ActorChainChunkFirstWordEntryOwner *owner_1C8;
    u8 pad_1CC[4];
    struct ActorChainChunkFirstWordNode *next_1D0;
} ActorChainChunkFirstWordNode;

void *actor_chain_chunk_first_word(ActorChainChunkFirstWordNode *root, s32 index)
{
    ActorChainChunkFirstWordNode *node;
    ActorChainChunkFirstWordEntryTable *table;
    ActorChainChunkFirstWordEntry *entry;

    table = root->owner_1C8->table_014;
    if (table->count > index) {
        table = (ActorChainChunkFirstWordEntryTable *)((u8 *)table + index * 4);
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
            table = (ActorChainChunkFirstWordEntryTable *)((u8 *)table + index * 4);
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
