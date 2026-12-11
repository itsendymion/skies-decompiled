typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct LightEffectSetAnimRangeRecord {
    s16 first;
    s16 second;
} LightEffectSetAnimRangeRecord;

extern void texcoord_clear_tree_flags(void *value);

int light_effect_set_anim_range(void *unused, u8 *object, LightEffectSetAnimRangeRecord *record)
{
    texcoord_clear_tree_flags(*(void **)(object + 0xE4));

    *(s16 *)(object + 0x1FE) = record->second;
    *(s16 *)(object + 0x200) = record->first;
    *(u32 *)(object + 0x188) |= 1;

    if (record->second != 0 && record->first != 0) {
        *(s16 *)(object + 0x1FC) = 2;
    } else if (record->second != 0) {
        *(s16 *)(object + 0x1FC) = 0;
    } else {
        *(s16 *)(object + 0x1FC) = 1;
    }

    return 0;
}
