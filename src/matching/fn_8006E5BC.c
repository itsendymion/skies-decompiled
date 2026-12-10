typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn8006E5BCEntry {
    u32 key;
    u32 data;
    u32 field_08;
    u32 field_0C;
} Fn8006E5BCEntry;

typedef struct Fn8006E5BCBlock {
    u32 field_00;
    s16 count_04;
    s16 field_06;
    Fn8006E5BCEntry entries_08[];
} Fn8006E5BCBlock;

int battle_resource_block_keys_unique(Fn8006E5BCBlock *block)
{
    s16 count = block->count_04;
    Fn8006E5BCEntry *entries = block->entries_08;
    u32 key;
    s16 outer;
    s16 inner;

    if (count <= 1) {
        return 1;
    }

    for (outer = 0; outer < count - 1; outer++) {
        key = entries[outer].key;

        for (inner = outer + 1; inner < count; inner++) {
            if (key == entries[inner].key) {
                return 0;
            }
        }
    }

    return 1;
}
