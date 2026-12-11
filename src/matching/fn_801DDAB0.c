typedef signed int s32;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextureSlotAcquirePoint {
    s16 x;
    s16 y;
} TextureSlotAcquirePoint;

typedef struct TextureSlotAcquireResource {
    char pad_00[4];
    u32 count_04;
} TextureSlotAcquireResource;

typedef struct TextureSlotAcquireSlot {
    s32 state_00;
    void *handle_04;
    void *key_08;
    TextureSlotAcquireResource *resource_0C;
    void *field_10;
    TextureSlotAcquireResource *resource_14;
    void *field_18;
    u16 field_1C;
    s16 field_1E;
    s16 x_20;
    s16 y_22;
} TextureSlotAcquireSlot;

typedef struct TextureSlotAcquireManager {
    TextureSlotAcquireSlot *slots_00;
    s16 slot_count_04;
    s16 active_count_06;
} TextureSlotAcquireManager;

extern s32 texture_slot_compare_lists(TextureSlotAcquireResource *arg0, TextureSlotAcquireResource *arg1);
extern void *texture_slot_sample_grid(u16 *arg0, TextureSlotAcquireResource *arg1, s16 arg2, s16 arg3);
extern void *texcoord_table_build(void *arg0);

/*
 * Acquires a reference-counted resource slot for (key, other): a live
 * slot with the same key and matching entries is shared, otherwise the
 * first free slot is initialised. Returns &slot->handle_04 or null.
 */
void *texture_slot_acquire(TextureSlotAcquireManager *manager, void *key, TextureSlotAcquireResource *resource,
                  TextureSlotAcquireResource *other, TextureSlotAcquirePoint *point) {
    TextureSlotAcquireSlot *slot;
    TextureSlotAcquireSlot *selected;
    void *result;
    s32 i;
    s32 should_init;

    should_init = 1;
    if (manager->active_count_06 != 0) {
        slot = manager->slots_00;
        selected = 0;
        i = 0;
        while (i < manager->slot_count_04) {
            /* live slot: state_00 is its reference count (-1 = free) */
            if (slot->state_00 > -1) {
                if (key == slot->key_08) {
                    if (texture_slot_compare_lists(slot->resource_14, other) != 0) {
                        slot->state_00++;
                        selected = slot;
                        should_init = 0;
                        break;
                    }
                }
            /* remember the first free slot */
            } else if (selected == 0) {
                selected = slot;
            }
            slot++;
            i++;
        }
    } else {
        selected = manager->slots_00;
    }

    if (selected != 0) {
        if (should_init != 0) {
            if (point != 0) {
                selected->x_20 = point->x;
                selected->y_22 = point->y;
                selected->handle_04 = 0;
                selected->key_08 = key;
                selected->resource_0C = resource;
                selected->resource_14 = other;
                selected->field_18 = 0;
                selected->field_1E = -1;
                selected->field_10 = 0;
                selected->handle_04 = texcoord_table_build((char *)key + 8);
                selected->field_18 = texture_slot_sample_grid(&selected->field_1C, other, selected->x_20, selected->y_22);
            } else {
                selected->handle_04 = 0;
                selected->key_08 = key;
                selected->resource_0C = resource;
                selected->resource_14 = other;
                selected->field_18 = 0;
                selected->field_10 = 0;
                selected->field_18 = 0;
                selected->y_22 = -1;
                selected->x_20 = -1;
                selected->field_1E = -1;
                /* no zero-divisor check (retail) */
                selected->field_1C = other->count_04 / resource->count_04;
            }
            manager->active_count_06++;
            selected->state_00 = 1;
        }
        result = &selected->handle_04;
    } else {
        result = 0;
    }

    return result;
}
