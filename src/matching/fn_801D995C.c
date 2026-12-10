typedef unsigned char u8;
typedef unsigned long size_t;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct CompactSelectorRecord {
    u8 pad_00[0x04];
    u32 enabled_04;
    u8 pad_08[0x14];
    f32 x_1C;
    f32 y_20;
    f32 z_24;
} CompactSelectorRecord;

extern u8 scene_lights[];
extern f32 lbl_8034BE70;
extern f32 lbl_8034BE80;

extern void *memcpy(void *, const void *, size_t);

static inline f32 default_if_zero(f32 value) {
    if (lbl_8034BE70 != value) {
        return value;
    }
    return lbl_8034BE80;
}

void scene_light_set_colour(s32 selector, f32 x, f32 y, f32 z) {
    CompactSelectorRecord *record =
        (CompactSelectorRecord *)(scene_lights + 0x50);
    s32 enabled = 0;

    if (selector == 0x7FFFFFFF || selector == 1) {
        enabled = 1;
    }

    record->enabled_04 = ((u32)(-enabled | enabled)) >> 31;
    record->x_1C = default_if_zero(x);
    record->y_20 = default_if_zero(y);
    record->z_24 = default_if_zero(z);

    memcpy(scene_lights + 0x118, record, 0x28);
}
