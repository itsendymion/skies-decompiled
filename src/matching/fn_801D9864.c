typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct ParameterRecord {
    u32 header;
    u32 enabled;
    f32 first;
    f32 second;
    f32 third;
    u8 pad_14[8];
    f32 fourth;
    f32 fifth;
    f32 sixth;
} ParameterRecord;

extern u8 scene_lights[];
extern f32 lbl_8034BE70;
extern f32 lbl_8034BE7C;
extern void* memcpy(void*, const void*, unsigned long);

void scene_light_set_directional(s32 selector, f32 first, f32 second, f32 third,
                 f32 fourth, f32 fifth, f32 sixth) {
    ParameterRecord* record = (ParameterRecord*)(scene_lights + 0x78);
    s32 enabled = 0;

    if (selector == 0x7FFFFFFF || selector == 1) {
        enabled = 1;
    }
    record->enabled = ((u32)(-enabled | enabled)) >> 31;

    first = (lbl_8034BE70 != first) ? first : lbl_8034BE7C;
    record->first = first;
    second = (lbl_8034BE70 != second) ? second : lbl_8034BE7C;
    record->second = second;
    third = (lbl_8034BE70 != third) ? third : lbl_8034BE7C;
    record->third = third;
    fourth = (lbl_8034BE70 != fourth) ? fourth : lbl_8034BE7C;
    record->fourth = fourth;
    fifth = (lbl_8034BE70 != fifth) ? fifth : lbl_8034BE7C;
    record->fifth = fifth;
    sixth = (lbl_8034BE70 != sixth) ? sixth : lbl_8034BE7C;
    record->sixth = sixth;

    memcpy(scene_lights + 0x140, record, 0x28);
}
