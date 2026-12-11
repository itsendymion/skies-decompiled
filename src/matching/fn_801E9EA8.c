typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;
typedef double f64;

typedef struct FieldPuzzleFallingParticleStepVec3 {
    f32 x;
    f32 y;
    f32 z;
} FieldPuzzleFallingParticleStepVec3;

typedef struct FieldPuzzleFallingParticleStepChild {
    u8 pad_000[0x1C];
    f32 life_01c;
    u8 pad_020[0x18];
    f32 x_038;
    f32 y_03c;
    f32 z_040;
    s32 rotation_044;
    s32 rotation_048;
    s32 rotation_04c;
    f32 scale_050[3];
    u8 pad_05c[0x5C];
    f32 fall_0b8;
    u8 pad_0bc[0xAC];
    s16 state_168;
    u8 pad_16a[0x06];
    u16 dropped_170;
    u16 phase_172;
    u8 pad_174[0xBE];
    u16 index_232;
} FieldPuzzleFallingParticleStepChild;

typedef struct FieldPuzzleFallingParticleStepObject {
    u8 pad_00[0x08];
    u8 *resource_08;
    u8 pad_0c[0x0C];
    u8 flags_18;
    u8 pad_19[0x0B];
    FieldPuzzleFallingParticleStepChild *child_24;
} FieldPuzzleFallingParticleStepObject;

extern f32 camera_view[];
extern f32 field_puzzle_slots[];
extern s32 field_puzzle_marker_grown;
extern const f32 lbl_8034C028;
extern const f32 lbl_8034C050;
extern const f32 lbl_8034C058;
extern const f32 lbl_8034C05C;
extern const f32 lbl_8034C060;
extern const f32 lbl_8034C064;
extern const f32 lbl_8034C068;
extern const f32 lbl_8034C06C;
extern const f32 lbl_8034C070;
extern const f32 lbl_8034C074;
extern const f32 lbl_8034C078;
extern const f32 lbl_8034C07C;

extern s32 game_rand(void);
extern f64 fn_80262840(f32 value);
extern f64 fn_802622D8(f32 value);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const FieldPuzzleFallingParticleStepVec3 *vector);
extern void route_object_draw_with_textures(FieldPuzzleFallingParticleStepChild *child);

void field_puzzle_falling_particle_step(FieldPuzzleFallingParticleStepObject *object)
{
    FieldPuzzleFallingParticleStepChild *child;
    s32 rotation[3];
    f32 size;
    f32 radius;
    f32 angle;
    f32 height;
    s32 axis;

    if (object->resource_08[0x18] & 0x40) {
        object->flags_18 |= 0x40;
        return;
    }

    child = object->child_24;
    switch (child->state_168) {
    case 0:
        size = lbl_8034C028 * (lbl_8034C05C * (f32)game_rand()) + lbl_8034C058;
        angle = lbl_8034C060 * (f32)(game_rand() % 360);
        radius = lbl_8034C064 * (lbl_8034C05C * (f32)game_rand());
        height = lbl_8034C06C * (lbl_8034C05C * (f32)game_rand()) + lbl_8034C068;
        child->scale_050[0] = size;
        child->scale_050[1] = size;
        child->scale_050[2] = size;
        child->x_038 = radius * fn_80262840(angle) + field_puzzle_slots[child->index_232 * 3];
        child->z_040 = radius * fn_802622D8(angle) + field_puzzle_slots[child->index_232 * 3 + 2];
        if (child->dropped_170 == 0) {
            child->y_03c = (height + field_puzzle_slots[child->index_232 * 3 + 1]) - lbl_8034C070 * (lbl_8034C05C * (f32)game_rand());
            child->dropped_170 = 1;
        } else {
            child->y_03c = height + field_puzzle_slots[child->index_232 * 3 + 1];
        }
        child->life_01c = lbl_8034C074;
        child->fall_0b8 = lbl_8034C07C * (lbl_8034C05C * (f32)game_rand()) + lbl_8034C078;
        child->phase_172 = game_rand() % 8;
        child->state_168++;
        break;
    case 1:
        child->y_03c -= child->fall_0b8;
        child->life_01c -= (f32)(game_rand() % 15 + 5);
        if (child->life_01c <= 0.0f) {
            child->life_01c = 0.0f;
            child->state_168 = 0;
            if (field_puzzle_marker_grown == 1) {
                child->state_168 = 2;
            }
        }
        angle_pitch_and_yaw_of_vector(rotation, (const FieldPuzzleFallingParticleStepVec3 *)((u8 *)camera_view + 0xC));
        child->rotation_044 = rotation[0] - 0x4000;
        child->rotation_048 = rotation[1];
        child->rotation_04c = rotation[2];
        route_object_draw_with_textures(child);
        if (child->phase_172 < 4) {
            for (axis = 0; axis < 3; axis++) {
                child->scale_050[axis] += lbl_8034C050;
            }
        } else {
            for (axis = 0; axis < 3; axis++) {
                child->scale_050[axis] -= lbl_8034C050;
            }
        }
        if (child->phase_172++ >= 8) {
            child->phase_172 = 0;
        }
        break;
    case 2:
        if (field_puzzle_marker_grown == 0) {
            child->state_168 = 0;
        }
        break;
    }
}
