typedef unsigned int u32;

typedef struct Fn800A1ABCList {
    u32 count;
    u32 values[];
} Fn800A1ABCList;

typedef struct Fn800A1ABCInner {
    char pad_0[0x10];
    Fn800A1ABCList *list;
} Fn800A1ABCInner;

typedef struct Fn800A1ABCRoot {
    char pad_0[0x1c8];
    Fn800A1ABCInner *inner;
} Fn800A1ABCRoot;

/* Returns &values[index] of the effect input's count-prefixed list
 * (root +0x1C8 -> +0x10), or null when index >= count. */
void *effect_parameter_address(Fn800A1ABCRoot *root, u32 index) {
    Fn800A1ABCList *list = root->inner->list;

    if (index >= list->count) {
        return 0;
    }

    return &list->values[index];
}
