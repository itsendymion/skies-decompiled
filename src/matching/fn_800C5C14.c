typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ColorKey {
    u8 tag;
    u8 red;
    u8 green;
    u8 blue;
    s32 duration;
} ColorKey;

extern const f32 lbl_803490D0;

s32 map_object_step_colour_keys(u8 *object)
{
    s16 *index = (s16 *)(object + 0x200);
    s16 *phase = (s16 *)(object + 0x202);
    f32 *current = (f32 *)(object + 0x20);
    f32 *target = (f32 *)(object + 0x250);

    if (*phase <= 1) {
        u8 *table;
        ColorKey *keys;
        ColorKey *key;

        current[0] = target[0];
        current[1] = target[1];
        current[2] = target[2];

        table = *(u8 **)(object + 0x264);

        ++*index;
        keys = (ColorKey *)table + 1;

        {
            s16 count = *(s16 *)(*(u8 **)(object + 0x264) + 4);

            if (count <= *index) {
                *index = 0;
            }
        }

        key = keys + *index;
        target[0] = (f32)(key->red - 255) / lbl_803490D0;
        target[1] = (f32)(key->green - 255) / lbl_803490D0;
        target[2] = (f32)(key->blue - 255) / lbl_803490D0;
        *phase = key->duration;
    } else {
        f32 fraction = *phase;

        current[0] += (target[0] - current[0]) / fraction;
        current[1] += (target[1] - current[1]) / fraction;
        current[2] += (target[2] - current[2]) / fraction;
        --*phase;
    }

    return 3;
}
