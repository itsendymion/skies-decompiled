typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ActorEntryTableReleaseEntry {
    char pad_00[0x8];
    void *model_08;
    char pad_0C[0x14];
    void *heap_20;
    void *resource_24;
    char pad_28[0x4];
} ActorEntryTableReleaseEntry;

typedef struct ActorEntryTableReleaseObj {
    char pad_000[0x1AC];
    u32 field_1AC;
    u32 field_1B0;
    char pad_1B4[0x64];
    s32 count_218;
    char pad_21C[0x40];
    void *entries_25C;
} ActorEntryTableReleaseObj;

extern char uv_manager;

extern void texture_slot_release(void *heap, void *resource);
extern void texture_slot_free_allocation(void *resource);
extern void texture_cache_release_list(void *model, s32 value);
extern void arena_free_list0_clone(void *resource);

void actor_entry_table_release(ActorEntryTableReleaseObj *obj) {
    s32 count;

    if ((count = obj->count_218) > 0) {
        void *base = obj->entries_25C;

        if (base != 0) {
            ActorEntryTableReleaseEntry *entry = (ActorEntryTableReleaseEntry *)((u8 *)base + 0x18);

            do {
                if (entry->heap_20 != 0) {
                    texture_slot_release(&uv_manager, entry->heap_20);
                }
                if (entry->resource_24 != 0) {
                    texture_slot_free_allocation(entry->resource_24);
                }
                if (entry->model_08 != 0) {
                    texture_cache_release_list(entry->model_08, 0);
                }
                count--;
                entry++;
            } while (count > 0);

            arena_free_list0_clone(base);
            obj->entries_25C = 0;
        }
    }

    obj->field_1AC = 0;
    obj->field_1B0 = 0;
}
