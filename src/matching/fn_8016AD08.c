typedef unsigned char u8;

typedef struct ResourceSlotsReleaseModelsNested {
    u8 pad_00[0x20];
    void *resource_20;
} ResourceSlotsReleaseModelsNested;

typedef struct ResourceSlotsReleaseModelsOwner {
    u8 pad_00[4];
    ResourceSlotsReleaseModelsNested *nested_04;
} ResourceSlotsReleaseModelsOwner;

extern ResourceSlotsReleaseModelsOwner *resource_slot0;
extern ResourceSlotsReleaseModelsOwner *resource_slot1;
extern ResourceSlotsReleaseModelsOwner *resource_slot2;
extern ResourceSlotsReleaseModelsOwner *resource_slot3;

extern void texture_cache_release_list(void *resource, int mode);
extern void arena_free_list0_clone(void *resource);

void resource_slots_release_models(void) {
    if (resource_slot0 != 0) {
        texture_cache_release_list(resource_slot0->nested_04->resource_20, 1);
        arena_free_list0_clone(resource_slot0);
        resource_slot0 = 0;
    }
    if (resource_slot1 != 0) {
        texture_cache_release_list(resource_slot1->nested_04->resource_20, 1);
        arena_free_list0_clone(resource_slot1);
        resource_slot1 = 0;
    }
    if (resource_slot2 != 0) {
        texture_cache_release_list(resource_slot2->nested_04->resource_20, 1);
        arena_free_list0_clone(resource_slot2);
        resource_slot2 = 0;
    }
    if (resource_slot3 != 0) {
        texture_cache_release_list(resource_slot3->nested_04->resource_20, 1);
        arena_free_list0_clone(resource_slot3);
        resource_slot3 = 0;
    }
}
