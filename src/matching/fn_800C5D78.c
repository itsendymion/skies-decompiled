typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern const float lbl_803490D0;
extern void route_update_detailed_draw_and_animate(void *object);
extern void route_update_simple_draw_and_animate(void *object);
extern void route_object_draw_plain_wrapped(void *object);
extern void keyframe_animation_advance(void *state);
extern void map_object_step_colour_keys(void *object);
extern void texcoord_translate_tree(void *object, int first, int second, int mode);

int map_object_step_texture(u8 *object)
{
    if ((*(s32 *)(object + 0x188) & 1) != 0) {
        if (*(void **)(object + 0xE8) != 0) {
            route_update_detailed_draw_and_animate(object);
        } else {
            route_update_simple_draw_and_animate(object);
        }
        keyframe_animation_advance(*(void **)(object + 0x1B0));
    } else {
        route_object_draw_plain_wrapped(object);
    }

    if ((*(s32 *)(object + 0x188) & 2) != 0) {
        s16 *index = (s16 *)(object + 0x1FC);
        s16 *phase = (s16 *)(object + 0x1FE);

        if (*phase <= 1) {
            u8 *table;
            s16 *keys;

            *(float *)(object + 0x1C) = *(float *)(object + 0x24C);
            table = *(u8 **)(object + 0x25C);
            ++*index;
            keys = (s16 *)(table + 4);

            {
                s16 count = *(u8 *)(*(u8 **)(object + 0x25C));
                if (*index >= count) {
                    *index = 0;
                }
            }

            keys += *index * 2;
            *(float *)(object + 0x24C) = (float)(keys[0] - 255) / lbl_803490D0;
            *phase = keys[1];
        } else {
            *(float *)(object + 0x1C) +=
                (*(float *)(object + 0x24C) - *(float *)(object + 0x1C)) / (float)*phase;
            --*phase;
        }
    }

    if ((*(s32 *)(object + 0x188) & 4) != 0) {
        map_object_step_colour_keys(object);
    }

    if ((*(s32 *)(object + 0x188) & 8) != 0) {
        texcoord_translate_tree(*(void **)(object + 0xE4), *(s16 *)(object + 0x206),
                    *(s16 *)(object + 0x208), *(s16 *)(object + 0x204));
    }

    return 1;
}
