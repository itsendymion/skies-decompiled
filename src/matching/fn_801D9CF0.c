typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldMotionState {
    u8 field_00[0x50];
    u32 active;
    u8 field_54[0x18];
    f32 value_x;
    f32 value_y;
    f32 value_z;
} FieldMotionState;

extern FieldMotionState scene_lights;
extern void light_bank1_set_ambient(f32 value_x, f32 value_y, f32 value_z);

void scene_light_set_first_ambient(f32 value_x, f32 value_y, f32 value_z) {
    scene_lights.active = 1;
    scene_lights.value_x = value_x;
    scene_lights.value_y = value_y;
    scene_lights.value_z = value_z;
    light_bank1_set_ambient(value_x, value_y, value_z);
}
