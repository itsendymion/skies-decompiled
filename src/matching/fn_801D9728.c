typedef unsigned char u8;
typedef unsigned long size_t;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct CompactSelectorRecord {
    u8 pad0[4];
    u32 enabled;
    f32 x0;
    f32 y0;
    f32 z0;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 x2;
    f32 y2;
} CompactSelectorRecord;

extern u8 scene_lights[];
extern f32 lbl_8034BE68;
extern f32 lbl_8034BE70;
extern f32 lbl_8034BE74;
extern f32 lbl_8034BE78;
extern f32 lbl_8034BE7C;
extern void* memcpy(void*, const void*, size_t);

void scene_light_set_numbered(s32 index, s32 selector, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2) {
    CompactSelectorRecord* record = (CompactSelectorRecord*)(scene_lights + ((index + 3) * 0x28));
    s32 enabled = 0;

    if (selector == 0x7FFFFFFF || selector == 1) enabled = 1;
    record->enabled = ((u32)(-enabled | enabled)) >> 31;

    x0 = (lbl_8034BE70 != x0) ? x0 : lbl_8034BE68;
    record->x0 = x0;
    y0 = (lbl_8034BE70 != y0) ? y0 : lbl_8034BE68;
    record->y0 = y0;
    z0 = (lbl_8034BE70 != z0) ? z0 : lbl_8034BE68;
    record->z0 = z0;
    x1 = (lbl_8034BE70 != x1) ? x1 : lbl_8034BE74;
    record->x1 = x1;
    y1 = (lbl_8034BE70 != y1) ? y1 : lbl_8034BE78;
    record->y1 = y1;
    z1 = (lbl_8034BE70 != z1) ? z1 : lbl_8034BE7C;
    record->z1 = z1;
    x2 = (lbl_8034BE70 != x2) ? x2 : lbl_8034BE7C;
    record->x2 = x2;
    y2 = (lbl_8034BE70 != y2) ? y2 : lbl_8034BE7C;
    record->y2 = y2;

    memcpy(scene_lights + ((index + 8) * 0x28), record, 0x28);
}
