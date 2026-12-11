typedef unsigned char u8;
typedef signed int s32;

typedef struct Entry80167578 Entry80167578;

typedef struct ActorChainChunkPayloadEntryTable {
    s32 count;
    Entry80167578 *entries[1];
} ActorChainChunkPayloadEntryTable;

typedef struct ActorChainChunkPayloadEntryOwner {
    u8 pad_000[0x14];
    ActorChainChunkPayloadEntryTable *table_014;
} ActorChainChunkPayloadEntryOwner;

typedef struct ActorChainChunkPayloadNode {
    u8 pad_000[0x1C8];
    ActorChainChunkPayloadEntryOwner *owner_1C8;
    u8 pad_1CC[4];
    struct ActorChainChunkPayloadNode *next_1D0;
} ActorChainChunkPayloadNode;

void *actor_chain_chunk_payload(ActorChainChunkPayloadNode *root, s32 index)
{
    ActorChainChunkPayloadNode *node;
    ActorChainChunkPayloadEntryTable *table;
    Entry80167578 *entry;

    table = root->owner_1C8->table_014;
    if (table->count > index) {
        table = (ActorChainChunkPayloadEntryTable *)((u8 *)table + index * 4);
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
            table = (ActorChainChunkPayloadEntryTable *)((u8 *)table + index * 4);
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
