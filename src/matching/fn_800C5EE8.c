typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

__declspec(section ".sdata") extern u8 uv_manager[];
extern const float lbl_803490D0;
extern const float lbl_803490E0;

extern void texture_cache_register_list(void *resource);
extern void *texture_slot_acquire(void *manager, void *key, void *resource,
                         void *other, void *point);
extern void *texture_slot_allocate_placeholder(void);
extern void texture_slot_release(void *manager, void *allocation);
extern void keyframe_animation_start(void *animation, void *table, s16 frame, s32 mode);
extern int actor_switch_motion(s32 index, void *state, float value);
extern void object_textures_register(void *object);
extern void *command_record_find_key(void *record, s16 value);
extern void map_object_take_textures(void *object, void *record);

void map_object_texture_setup(u8 *object)
{
    u8 *state;
    u8 *definition;
    u8 *resource;
    s32 value;

    value = 0;
    state = *(u8 **)(object + 0x1C8);
    definition = *(u8 **)(state + 0x10);

    if (*(u32 *)(definition + 0x0) > 10U) {
        value = *(s32 *)(definition + 0x28);
        if (value > 0 && *(s32 *)(definition + 0x2C) <= 0) {
            value = 0;
        }
    }

    if (value != 0) {
        resource = *(u8 **)(object + 0x100);
        {
            u8 *candidate = *(u8 **)(state + 0x20);
            if (candidate != 0 && *(void **)(candidate + 4) != 0) {
                resource = candidate;
            }
        }

        texture_cache_register_list(resource);
        if (value < 0) {
            *(void **)(object + 0x1AC) =
                texture_slot_acquire(uv_manager, *(void **)(object + 0xE4),
                            *(void **)(object + 0x100), resource, 0);
        } else {
            s16 point[2];

            point[0] = (s16)value;
            point[1] = (s16)*(s32 *)(definition + 0x2C);
            *(void **)(object + 0x1AC) =
                texture_slot_acquire(uv_manager, *(void **)(object + 0xE4),
                            *(void **)(object + 0x100), resource, point);
        }

        if (*(void **)(object + 0x1AC) != 0) {
            *(void **)(object + 0x1B0) = texture_slot_allocate_placeholder();
            if (*(void **)(object + 0x1B0) == 0) {
                texture_slot_release(uv_manager, *(void **)(object + 0x1AC));
                *(void **)(object + 0x1AC) = 0;
            }
        }
        *(void **)(object + 0x100) = resource;
    } else {
        object_textures_register(object);
    }

    if (*(void **)(*(u8 **)(state + 0x1C)) != 0) {
        s32 duration;

        duration = *(u32 *)(definition + 0x0) > 11U
                       ? *(s32 *)(definition + 0x30)
                       : 1;
        actor_switch_motion(0, object, (float)duration / lbl_803490E0);
    }

    if (*(u32 *)(definition + 0x0) > 12U) {
        void *entry;

        if (*(void **)(object + 0x1AC) != 0) {
            entry = command_record_find_key(definition + 0x34, 2);
            if (entry != 0) {
                s16 *point = (s16 *)((u8 *)entry + 4);
                s32 words = ((point[0] - 1) * 4 + 8) / 4;
                if (words == *(s16 *)entry) {
                    if (*(void **)(object + 0x1B0) != 0) {
                        *(void **)(object + 0x260) = point;
                        keyframe_animation_start(*(void **)(object + 0x1B0),
                                     (u8 *)point + 4, point[0], 1);
                        *(s32 *)(object + 0x188) |= 1;
                    } else {
                        *(s32 *)(object + 0x188) &= ~1;
                    }
                }
            }
        }

        entry = command_record_find_key(definition + 0x34, 3);
        if (entry != 0) {
            u8 *point = (u8 *)entry + 4;
            s32 words = ((point[0] - 1) * 4 + 8) / 4;
            if (words == *(s16 *)entry) {
                *(void **)(object + 0x25C) = point;
                *(s16 *)(object + 0x1FC) = 0;
                *(float *)(object + 0x1C) =
                    (float)(point[1] - 255) / lbl_803490D0;
                *(float *)(object + 0x24C) =
                    (float)(*(s16 *)(point + 4) - 255) / lbl_803490D0;
                *(s16 *)(object + 0x1FE) = *(s16 *)(point + 6);
                *(s32 *)(object + 0x188) |= 2;
            }
        }

        entry = command_record_find_key(definition + 0x34, 4);
        if (entry != 0) {
            u8 *point = (u8 *)entry + 4;
            s32 words = ((*(s16 *)(point + 4) - 1) * 8 + 16) / 4;
            if (words == *(s16 *)entry) {
                *(void **)(object + 0x264) = point;
                *(s16 *)(object + 0x200) = 0;
                *(float *)(object + 0x20) =
                    (float)(point[1] - 255) / lbl_803490D0;
                *(float *)(object + 0x24) =
                    (float)(point[2] - 255) / lbl_803490D0;
                *(float *)(object + 0x28) =
                    (float)(point[3] - 255) / lbl_803490D0;
                *(float *)(object + 0x250) =
                    (float)(point[9] - 255) / lbl_803490D0;
                *(float *)(object + 0x254) =
                    (float)(point[10] - 255) / lbl_803490D0;
                *(float *)(object + 0x258) =
                    (float)(point[11] - 255) / lbl_803490D0;
                /* The stored phase is the low half of the big-endian word. */
                *(s16 *)(object + 0x202) = (s16)*(s32 *)(point + 12);
                *(s32 *)(object + 0x188) |= 4;
            }
        }

        entry = command_record_find_key(definition + 0x34, 5);
        if (entry != 0) {
            u8 *point = (u8 *)entry + 4;

            if ((u32)*(s16 *)entry == 1U) {
                map_object_take_textures(object, point);
            }
        }
    }
}
