typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleResourceBlockKeysUniqueEntry {
    u32 key;
    u32 data;
    u32 field_08;
    u32 field_0C;
} BattleResourceBlockKeysUniqueEntry;

typedef struct BattleResourceBlockKeysUniqueBlock {
    u32 field_00;
    s16 count_04;
    s16 field_06;
    BattleResourceBlockKeysUniqueEntry entries_08[];
} BattleResourceBlockKeysUniqueBlock;

int battle_resource_block_keys_unique(BattleResourceBlockKeysUniqueBlock *block)
{
    s16 count = block->count_04;
    BattleResourceBlockKeysUniqueEntry *entries = block->entries_08;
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
