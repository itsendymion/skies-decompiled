typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldMotionControl {
    u32 active;
} FieldMotionControl;

typedef struct FieldMotionPosition {
    f32 value_x;
    f32 value_y;
    f32 value_z;
} FieldMotionPosition;

extern u8 scene_lights[];
extern void light_bank1_set_ambient(f32 value_x, f32 value_y, f32 value_z);
extern void light_bank2_set_ambient(f32 value_x, f32 value_y, f32 value_z);

void scene_light_set_ambient(f32 value_x, f32 value_y, f32 value_z) {
    ((FieldMotionControl *)(scene_lights + 0x50))->active = 1;
    ((FieldMotionPosition *)(scene_lights + 0x6C))->value_x = value_x;
    ((FieldMotionPosition *)(scene_lights + 0x6C))->value_y = value_y;
    ((FieldMotionPosition *)(scene_lights + 0x6C))->value_z = value_z;
    light_bank1_set_ambient(value_x, value_y, value_z);

    ((FieldMotionControl *)(scene_lights + 0x118))->active = 1;
    ((FieldMotionPosition *)(scene_lights + 0x134))->value_x = value_x;
    ((FieldMotionPosition *)(scene_lights + 0x134))->value_y = value_y;
    ((FieldMotionPosition *)(scene_lights + 0x134))->value_z = value_z;
    light_bank2_set_ambient(value_x, value_y, value_z);
}
