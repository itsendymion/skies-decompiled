typedef unsigned int u32;

typedef struct Fn80047EDCVector {
    float x;
    float y;
    float z;
} Fn80047EDCVector;

typedef struct Fn80047EDCEntry {
    void *position_data;
    unsigned char *index_data;
    void *attribute_data;
    u32 count;
    void *render_data;
    u32 mode;
    Fn80047EDCVector origin;
    Fn80047EDCVector delta;
    Fn80047EDCVector color;
} Fn80047EDCEntry;

typedef struct Fn80047EDCContainer {
    u32 count;
    Fn80047EDCEntry *entries;
} Fn80047EDCContainer;

extern void *memset(void *destination, int value, unsigned long size);
extern void arena_free_list0_clone(void *resource);

void battle_fragments_free(Fn80047EDCContainer *container)
{
    Fn80047EDCEntry *entry;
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
