typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct FallingParticleMoveObject {
    char pad_000[0x38];
    f32 x_038;
    f32 y_03c;
    f32 z_040;
    s32 rot_044[3];
    char pad_050[0x0C];
    f32 field_05c;
    f32 field_060;
    f32 field_064;
    char pad_068[0x58];
    s32 velocity_c0;
    s32 velocity_c4;
    char pad_c8[0x3C];
    f32 x_104;
    f32 y_108;
    f32 z_10c;
    s32 field_110;
    char pad_114[0x40];
    f32 field_154;
    f32 field_158;
    f32 field_15c;
    f32 field_160;
    char pad_164[0x54];
    void *pending_1b8;
    char pad_1bc[0x90];
    f32 field_24c;
} FallingParticleMoveObject;

extern const f32 lbl_80349260;
extern const f32 lbl_80349264;
extern const f32 lbl_80349268;
extern const f32 lbl_8034926C;
extern void rotation_length_vector(Vec3 *destination, const s32 rotation[3], f32 scale);
extern s32 angle_difference_wrapped(s32 angle, s32 offset);
extern int ground_floor_position(Vec3 *position, void *collision);
extern void arena_free_list0_clone(void *value);
extern int fade_layer_object_shown(FallingParticleMoveObject *object);
extern void route_object_draw_plain_wrapped(FallingParticleMoveObject *object);

#pragma fp_contract on

void falling_particle_move(FallingParticleMoveObject *object)
{
    Vec3 direction;
    s32 angle;
    s32 other_angle;
    s32 other_angle_abs;
    s32 angle_abs;

    object->x_038 += object->field_158 * object->field_24c + object->field_05c;
    object->y_03c += object->field_060;
    object->z_040 += object->field_160 * object->field_24c + object->field_064;
    object->rot_044[0] += object->velocity_c0;
    object->rot_044[1] += object->velocity_c4;

    rotation_length_vector(&direction, object->rot_044, object->field_060);

    if (lbl_80349260 > direction.y) {
        direction.x = -direction.x;
        direction.y = -direction.y;
        direction.z = -direction.z;
    }

    if (lbl_80349264 < direction.y) {
        object->field_05c = direction.x;
        object->field_060 += direction.y;
        object->field_064 = direction.z;
    }

    object->field_060 += object->field_15c;

    angle = angle_difference_wrapped(0x4000, object->rot_044[0]);
    other_angle = angle_difference_wrapped(0xC000, object->rot_044[0]);
    angle_abs = angle;
    if (angle_abs < 0) {
        angle_abs = -angle_abs;
    }
    other_angle_abs = other_angle;
    if (other_angle_abs < 0) {
        other_angle_abs = -other_angle_abs;
    }
    if (angle_abs > other_angle_abs) {
        angle = other_angle;
    }
    if (angle != 0) {
        object->field_110 = angle / 32;
    }
    object->velocity_c0 += object->field_110;

    if (lbl_80349268 > object->field_24c) {
        object->field_24c += lbl_8034926C;
    }

    if (object->pending_1b8 != 0) {
        direction.x = object->x_038;
        direction.y = object->y_03c;
        direction.z = object->z_040;
        if (ground_floor_position(&direction, object->pending_1b8) == 0) {
            direction.x = object->x_104;
            object->x_038 = direction.x;
            direction.z = object->z_10c;
            object->z_040 = direction.z;
            if (ground_floor_position(&direction, object->pending_1b8) == 0) {
                object->y_03c = object->y_108;
                object->rot_044[0] += angle;
                object->field_110 = 0;
                object->velocity_c0 = 0;
                object->velocity_c4 = 0;
                object->field_064 = lbl_80349260;
                object->field_060 = lbl_80349260;
                object->field_05c = lbl_80349260;
                object->field_160 = lbl_80349260;
                object->field_15c = lbl_80349260;
                object->field_158 = lbl_80349260;
                arena_free_list0_clone(object->pending_1b8);
                object->pending_1b8 = 0;
            }
        }
    }

    fade_layer_object_shown(object);
    route_object_draw_plain_wrapped(object);
}
