#pragma fp_contract on
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Position {
    Vec3 position;
    u8 pad_0C[4];
    s32 angle_10;
} Position;

typedef struct CollisionState {
    u8 pad_00[0x24];
    u16 flags_24;
    u8 pad_26[0x0E];
} CollisionState;

extern u8 floor_probe_accepted_samples[];
extern u16 floor_encounter_zone;
extern s32 player_footprint_points;
extern const f32 lbl_80349E18;
extern const f32 lbl_80349E40;
extern const f32 lbl_80349E4C;
extern double __fabs(double value);

extern void words_copy_block(void *destination, const void *source, s32 size);
extern s32 ground_floor_position(Vec3 *position, CollisionState *collision);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_y(void *matrix, s32 angle);
extern void render_matrix_transform_point(void *matrix, const Vec3 *input, Vec3 *output);
extern f32 vector_normalise(Vec3 *vector);

static inline u8 collision_flags(CollisionState *collision)
{
    return collision->flags_24;
}

s32 floor_probe_sample_points(s32 mode, Position *position, Vec3 *offsets,
                CollisionState *collision)
{
    u8 flags;
    f32 matrix[4][4];
    Vec3 samples[3];
    CollisionState initial_collision;
    CollisionState accepted_collision;
    Vec3 vector;
    Vec3 direction;
    f32 distance;
    f32 scale;
    f32 step;
    s32 result;
    s32 index;
    s32 probe;

    result = 0;
    words_copy_block(&initial_collision, collision, 0x34);
    samples[mode - 1].x = position->position.x;
    samples[mode - 1].y = position->position.y;
    samples[mode - 1].z = position->position.z;
    probe = ground_floor_position(&samples[mode - 1], collision);
    if (probe == 1 && (collision->flags_24 & 0x4800) == 0x4800) {
        probe = 0;
    }
    if (probe != 1) {
        result |= 4;
    } else {
        if (player_footprint_points == 0 &&
            (f32)__fabs((f64)(samples[mode - 1].y - position->position.y)) >
                lbl_80349E4C) {
            result |= 4;
        } else {
            words_copy_block(&accepted_collision, collision, 0x34);
        }
    }

    flags = collision_flags(collision);
    for (index = 0; index < mode - 1; index++) {
        vector.x = offsets->x;
        vector.y = offsets->y;
        vector.z = offsets->z;
        offsets++;
        render_matrix_set_identity(matrix);
        render_matrix_rotate_y(matrix, position->angle_10);
        render_matrix_transform_point(matrix, &vector, &samples[index]);
        samples[index].x = position->position.x + samples[index].x;
        samples[index].y = position->position.y + samples[index].y;
        samples[index].z = position->position.z + samples[index].z;

        probe = ground_floor_position(&samples[index], collision);
        if (probe == 1 && (collision->flags_24 & 0x4800) == 0x4800) {
            probe = 0;
        }
        if (probe != 1) {
            result |= 1 << index;
        } else {
            direction.x = samples[index].x - position->position.x;
            direction.y = lbl_80349E18;
            direction.z = samples[index].z - position->position.z;
            distance = vector_normalise(&direction);
            samples[index].x = samples[mode - 1].x;
            samples[index].y = samples[mode - 1].y;
            samples[index].z = samples[mode - 1].z;
            scale = lbl_80349E40;
            step = scale;

            while (1) {
                if (scale > distance) {
                    scale = distance;
                }
                vector.x = position->position.x + direction.x * scale;
                vector.y = lbl_80349E18;
                vector.z = position->position.z + direction.z * scale;
                probe = ground_floor_position(&vector, collision);
                if (probe == 1 &&
                    (collision->flags_24 & 0x4800) == 0x4800) {
                    probe = 0;
                }
                if (probe != 1) {
                    result |= 1 << index;
                    break;
                }
                if (player_footprint_points == 0 &&
                    (f32)__fabs((f64)(vector.y - samples[index].y)) >
                        lbl_80349E4C) {
                    result |= 1 << index;
                    break;
                }
                samples[index].x = vector.x;
                samples[index].y = vector.y;
                samples[index].z = vector.z;
                if (scale >= distance) {
                    break;
                }
                scale += step;
            }
        }
    }

    if (result == 0) {
        floor_encounter_zone = flags & 0x0F;
        position->position.x = samples[mode - 1].x;
        position->position.y = samples[mode - 1].y;
        position->position.z = samples[mode - 1].z;
        words_copy_block(floor_probe_accepted_samples, samples, 0x24);
        words_copy_block(collision, &accepted_collision, 0x34);
    } else {
        words_copy_block(collision, &initial_collision, 0x34);
    }
    return result;
}
