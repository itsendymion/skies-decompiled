typedef unsigned int u32;

typedef struct BattleFragmentsFreeVector {
    float x;
    float y;
    float z;
} BattleFragmentsFreeVector;

typedef struct BattleFragmentsFreeEntry {
    void *position_data;
    unsigned char *index_data;
    void *attribute_data;
    u32 count;
    void *render_data;
    u32 mode;
    BattleFragmentsFreeVector origin;
    BattleFragmentsFreeVector delta;
    BattleFragmentsFreeVector color;
} BattleFragmentsFreeEntry;

typedef struct BattleFragmentsFreeContainer {
    u32 count;
    BattleFragmentsFreeEntry *entries;
} BattleFragmentsFreeContainer;

extern void *memset(void *destination, int value, unsigned long size);
extern void arena_free_list0_clone(void *resource);

void battle_fragments_free(BattleFragmentsFreeContainer *container)
{
    BattleFragmentsFreeEntry *entry;
    u32 i;

    if (container != 0) {
        if (container->entries != 0) {
            entry = container->entries;
            for (i = 0; i < container->count; entry++, i++) {
                if (entry->position_data != 0) {
                    arena_free_list0_clone(entry->position_data);
                }
                if (entry->index_data != 0) {
                    arena_free_list0_clone(entry->index_data);
                }
                if (entry->attribute_data != 0) {
                    arena_free_list0_clone(entry->attribute_data);
                }
                memset(entry, 0, sizeof(*entry));
            }

            arena_free_list0_clone(container->entries);
            memset(container, 0, sizeof(*container));
        }
    }
}
