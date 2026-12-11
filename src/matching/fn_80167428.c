typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ActorChainFindEntryVec {
    int x;
    int y;
    int z;
} ActorChainFindEntryVec;

typedef struct ActorChainFindEntryVecArray {
    ActorChainFindEntryVec *items;
    u32 count;
} ActorChainFindEntryVecArray;

typedef struct ActorChainFindEntryVecOwner {
    u8 pad_000[0x20];
    ActorChainFindEntryVecArray *array_020;
} ActorChainFindEntryVecOwner;

typedef struct ActorChainFindEntryNode {
    u8 pad_000[0x1C8];
    ActorChainFindEntryVecOwner *owner_1C8;
    u8 pad_1CC[4];
    struct ActorChainFindEntryNode *next_1D0;
} ActorChainFindEntryNode;

ActorChainFindEntryVec *actor_chain_find_entry(ActorChainFindEntryNode *root, u32 index)
{
    ActorChainFindEntryNode *node;
    ActorChainFindEntryVecArray *array;

    array = root->owner_1C8->array_020;
    if (index < array->count) {
        return &array->items[index];
    }

    for (node = root->next_1D0; node != 0; node = node->next_1D0) {
        array = node->owner_1C8->array_020;
        if (index < array->count) {
            return &array->items[index];
        }
    }

    return 0;
}
