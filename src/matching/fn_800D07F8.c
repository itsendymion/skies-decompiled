typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct PlayerGroundAgainstCollisionVector {
    f32 x;
    f32 y;
    f32 z;
} PlayerGroundAgainstCollisionVector;

typedef struct PlayerGroundAgainstCollisionResource {
    u8 pad_000[0x24];
    u16 flags;
    u8 pad_026[0x0A];
    u16 status;
} PlayerGroundAgainstCollisionResource;

typedef struct PlayerGroundAgainstCollisionState {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u8 pad_044[0x120];
    f32 field_164;
    u8 pad_168[0x50];
    PlayerGroundAgainstCollisionResource *resource_1B8;
    u8 pad_1BC[0xA0];
    PlayerGroundAgainstCollisionVector *vector_25C;
} PlayerGroundAgainstCollisionState;

__declspec(section ".sdata2") extern const f32 lbl_803492FC;
__declspec(section ".sdata2") extern const f32 lbl_80349310;
__declspec(section ".sdata2") extern const f32 lbl_80349318;
__declspec(section ".sdata2") extern const f32 lbl_8034931C;
__declspec(section ".sdata2") extern const f32 lbl_80349350;
__declspec(section ".sdata2") extern const f32 lbl_80349374;
__declspec(section ".sdata2") extern const f32 lbl_80349378;

extern u32 floor_mesh_id_pair[];
extern f32 ship_push_velocity[3];
extern f32 ship_ground_height;
extern s32 ship_push_fed;
extern u16 floor_encounter_zone;
extern f32 encounter_move_amount;

extern double __fabs(double value);
extern void *ground_floor_named_mesh(
    PlayerGroundAgainstCollisionVector *vector,
    PlayerGroundAgainstCollisionResource *resource,
    s32 limit,
    u16 value
);
extern void push_vector_add_capped(f32 *out, const f32 *add, f32 magnitude);

#pragma fp_contract on

void *player_ground_against_collision(PlayerGroundAgainstCollisionState *state) {
    PlayerGroundAgainstCollisionVector vector;
    void *result = 0;

    if (state->resource_1B8 != 0) {
        state->resource_1B8->status = 1;
        vector.x = state->field_038;
        vector.y = lbl_803492FC + state->field_03C;
        vector.z = state->field_040;
        result = ground_floor_named_mesh(
            &vector,
            state->resource_1B8,
            0xFFFF,
            (u16)floor_mesh_id_pair[0]
        );
        state->resource_1B8->status = 4;

        if (result != 0) {
            PlayerGroundAgainstCollisionResource *resource = state->resource_1B8;
            u16 flags = resource->flags & 0xF;

            ship_ground_height = vector.y;
            floor_encounter_zone = flags;
        }

        if ((state->resource_1B8->flags & 0xFF00) == 0x8300 &&
            lbl_80349318 < state->field_03C &&
            lbl_80349374 >= state->field_03C) {
            vector.x = lbl_80349310;
            vector.y = lbl_8034931C;
            vector.z = lbl_80349310;
            ship_push_fed = 1;
            push_vector_add_capped(ship_push_velocity, (const f32 *)&vector, lbl_80349350);
        }
    }

    if (floor_encounter_zone < 1 || floor_encounter_zone > 9) {
        encounter_move_amount = lbl_80349310;
    } else {
        double absolute_double;
        f32 absolute;

        absolute_double = __fabs(state->field_164);
        absolute = (f32)absolute_double;

        if (lbl_80349310 < absolute) {
            absolute /= state->vector_25C->z;
            encounter_move_amount += lbl_80349378 * absolute;
        }
    }

    return result;
}
