typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Vec80167428 {
    int x;
    int y;
    int z;
} Vec80167428;

typedef struct VecArray80167428 {
    Vec80167428 *items;
    u32 count;
} VecArray80167428;

typedef struct VecOwner80167428 {
    u8 pad_000[0x20];
    VecArray80167428 *array_020;
} VecOwner80167428;

typedef struct Node80167428 {
    u8 pad_000[0x1C8];
    VecOwner80167428 *owner_1C8;
    u8 pad_1CC[4];
    struct Node80167428 *next_1D0;
} Node80167428;

Vec80167428 *actor_chain_find_entry(Node80167428 *root, u32 index)
{
    Node80167428 *node;
    VecArray80167428 *array;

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
