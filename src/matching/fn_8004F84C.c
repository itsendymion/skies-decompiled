typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_80348720;
extern const f32 lbl_80348724;
extern const f32 lbl_80348728;

void battle_command_light_default_vector(Vec3f* vector) {
    vector->x = lbl_80348720;
    vector->y = lbl_80348724;
    vector->z = lbl_80348728;
}
