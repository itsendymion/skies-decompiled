/* trail_layout_arc: lays out an owner's chain of trail nodes as a jittered arc from the owner to a target point.
 *
 *  1. Finds the far end: a point `reach_BC` ahead of the owner along its rotation when the settings carry an
 *     attachment, otherwise the attachment position of the target object (id `target_4C + owner id`), or the
 *     settings' fixed offset when that object does not exist. A nonzero `spread_98` moves it a random direction.
 *  2. Puts the first node on the owner with a random width (`base_60` plus up to `jitter_64`, 0.5 when negative).
 *  3. Measures the owner-to-end length (pow/sqrt), its direction angles (effect_rotation_from_points) and a bend radius.
 *  4. Places the remaining nodes at equal steps (`scale_258` of the way per node), each with a random width, and
 *     for every node that has a successor adds a `bend_6C` displacement (a rotated arc offset) and a random
 *     `twist_68` displacement.
 *
 * Stock GC/1.3.2 with the original unit flags. The grouped arc parameters and midpoint locals
 * give the saved segment length its retail register across the angle and random calls. */
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct TrailLayoutArcVec3 {
    f32 x;
    f32 y;
    f32 z;
} TrailLayoutArcVec3;

typedef struct TrailLayoutArcNode {
    TrailLayoutArcVec3 position_00;
    f32 width_0C;
    struct TrailLayoutArcNode *next_10;
} TrailLayoutArcNode;

typedef struct TrailLayoutArcSettings {
    u8 pad_00[0x4C];
    u32 target_4C;
    s32 mode_50;
    TrailLayoutArcVec3 offset_54;
    f32 base_60;
    f32 jitter_64;
    u32 twist_68;
    u32 bend_6C;
    s32 turn_70;
    u8 pad_74[0x24];
    f32 spread_98;
    u8 pad_9C[0x1C];
    void *attach_B8;
    f32 reach_BC;
} TrailLayoutArcSettings;

typedef struct TrailLayoutArcContainer {
    u8 pad_00[0x10];
    TrailLayoutArcSettings *settings_10;
} TrailLayoutArcContainer;

typedef struct TrailLayoutArcOwner {
    u8 pad_000[0x1C8];
    TrailLayoutArcContainer *container_1C8;
    u8 pad_1CC[0x10];
    s32 id_1DC;
    u8 pad_1E0[0x2C];
    s32 rotation_20C[3];
    u8 pad_218[0x14];
    u16 count_22C;
    u8 pad_22E[0x1E];
    TrailLayoutArcVec3 position_24C;
    f32 scale_258;
    TrailLayoutArcNode *nodes_25C;
} TrailLayoutArcOwner;

extern f32 trail_arc_bend_vector[4];
extern const double lbl_80348F50; /* 2.0 */

extern u32 game_rand(void);
extern double fn_802629F0(double base, double exponent);
extern f32 math_signed_sqrt(double value);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_transform_point(const void *matrix, const void *input, void *output);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void vector_rotate_by_angles(const void *input, void *output, s32 x, s32 y, s32 z);
extern void *actor_find_by_id(u32 id);
extern void *actor_script_target(void *root);
extern void *actor_node_pose_sample_at(void *object, s32 mode, f32 *first, s32 first_mode, f32 *second, s32 *second_mode, u32 final_mode);
extern void effect_rotation_from_points(TrailLayoutArcVec3 *from, TrailLayoutArcVec3 *to, u32 *out, s8 mode, u32 mask);

static inline f32 random_unit(void)
{
    return (1.0f / 32768.0f) * (f32)(s32)game_rand();
}

void trail_layout_arc(TrailLayoutArcOwner *owner)
{
    u8 matrix[0x40];
    TrailLayoutArcVec3 local;
    TrailLayoutArcVec3 start;
    u32 angles[3];
    TrailLayoutArcVec3 delta;
    TrailLayoutArcSettings *settings;
    TrailLayoutArcNode *cursor;
    s32 done;
    s32 index;
    TrailLayoutArcNode *node;
    s32 missing;
    s32 turn_x;
    s32 turn_y;
    s32 turn;
    void *handle;
    f32 length;
    f32 dy;
    f32 dx;
    f32 ey;
    f32 ex;
    f32 step_x;
    f32 acc_x;
    f32 step_y;
    f32 acc_y;
    f32 step_z;
    f32 acc_z;
    f32 half_step;
    f32 step;
    f32 spread;
    f32 dz;
    f32 ez;
    f32 offset;

    f32 radius2;
    f32 base;
    f32 jitter;
    f32 twist;
    f32 bend;
    f32 turn_unit;
    f32 mid_x;
    f32 mid_y;
    f32 mid_z;

    handle = 0;
    done = 0;
    missing = 0;
    settings = owner->container_1C8->settings_10;
    if (settings->attach_B8 != 0) {
        local.y = 0.0f;
        local.x = 0.0f;
        local.z = settings->reach_BC;
        vector_rotate_by_angles(&local, &local, owner->rotation_20C[0], owner->rotation_20C[1], owner->rotation_20C[2]);
        start.x = local.x + owner->position_24C.x;
        start.y = local.y + owner->position_24C.y;
        start.z = local.z + owner->position_24C.z;
    } else {
        if (settings->target_4C != 0) {
            handle = actor_find_by_id((u16)(settings->target_4C + owner->id_1DC));
        }
        if (handle == 0) {
            missing = 1;
        }
        if (handle != 0) {
            handle = actor_script_target(handle);
        }
        local.x = settings->offset_54.x;
        local.y = settings->offset_54.y;
        local.z = settings->offset_54.z;
        if (missing == 0) {
            actor_node_pose_sample_at(handle, settings->mode_50, &start.x, 0, &local.x, 0, 1);
        } else {
            start = local;
        }
    }

    spread = settings->spread_98;
    if (0.0f != spread) {
        render_matrix_set_identity(matrix);
        local.z = spread;
        local.y = 0.0f;
        local.x = 0.0f;
        turn_x = (s32)((65536.0f / 360.0f) * (360.0f * ((1.0f / 32768.0f) * (f32)(s32)game_rand())));
        turn_y = (s32)((65536.0f / 360.0f) * (360.0f * ((1.0f / 32768.0f) * (f32)(s32)game_rand())));
        render_matrix_rotate_zyx(matrix, turn_x, turn_y, 0);
        render_matrix_transform_point(matrix, &local, &delta);
        start.x += delta.x;
        start.y += delta.y;
        start.z += delta.z;
    }

    base = settings->base_60;
    jitter = settings->jitter_64 * ((1.0f / 32768.0f) * (f32)(s32)game_rand());
    node = owner->nodes_25C;
    node->position_00 = owner->position_24C;
    node->width_0C = jitter * ((1.0f / 32768.0f) * (f32)(s32)game_rand()) + base;
    if (node->width_0C < 0.0f) {
        node->width_0C = 0.5f;
    }

    index = 2;
    cursor = node->next_10;
    dy = (f32)fn_802629F0(start.y - owner->position_24C.y, lbl_80348F50);
    dx = (f32)fn_802629F0(start.x - owner->position_24C.x, lbl_80348F50);
    dz = (f32)fn_802629F0(start.z - owner->position_24C.z, lbl_80348F50);
    length = math_signed_sqrt(dz + (dx + dy));
    step = length / (f32)owner->count_22C;
    effect_rotation_from_points(&owner->position_24C, &start, angles, 0, 3);
    angles[2] = (s32)((65536.0f / 360.0f) * (360.0f * ((1.0f / 32768.0f) * (f32)(s32)game_rand())));

    radius2 = length;
    radius2 *= 0.4f + random_unit();
    radius2 *= 0.25f * radius2;
    mid_x = 0.5f * (start.x + owner->position_24C.x);
    mid_y = 0.5f * (start.y + owner->position_24C.y);
    mid_z = 0.5f * (start.z + owner->position_24C.z);
    step_x = owner->scale_258 * (start.x - owner->position_24C.x);
    step_y = owner->scale_258 * (start.y - owner->position_24C.y);
    step_z = owner->scale_258 * (start.z - owner->position_24C.z);
    acc_x = step_x;
    acc_y = step_y;
    acc_z = step_z;
    bend = 0.01f * (f32)settings->bend_6C;
    turn_unit = 360.0f / (f32)owner->count_22C;
    twist = (f32)settings->twist_68;
    turn = settings->turn_70;
    half_step = 0.5f * step;
    local.y = 0.0f;
    local.x = 0.0f;

    while (done == 0 || cursor != 0) {
        if (index > owner->count_22C) {
            done = 1;
            continue;
        }
        cursor->position_00.x = owner->position_24C.x + acc_x;
        acc_x += step_x;
        cursor->position_00.y = owner->position_24C.y + acc_y;
        acc_y += step_y;
        cursor->position_00.z = owner->position_24C.z + acc_z;
        acc_z += step_z;
        cursor->width_0C = jitter * ((1.0f / 32768.0f) * (f32)(s32)game_rand()) + base;
        if (cursor->width_0C < 0.0f) {
            cursor->width_0C = 0.5f;
        }
        if (cursor->next_10 != 0) {
            if (0.0f != bend) {
                ey = (f32)fn_802629F0(mid_y - cursor->position_00.y, lbl_80348F50);
                ex = (f32)fn_802629F0(mid_x - cursor->position_00.x, lbl_80348F50);
                ez = (f32)fn_802629F0(mid_z - cursor->position_00.z, lbl_80348F50);
                trail_arc_bend_vector[0] = math_signed_sqrt(radius2 - (ez + (ex + ey)));
                if (turn != 0) {
                    angles[2] += (s32)((65536.0f / 360.0f) * (3.0f * (turn_unit * ((1.0f / 32768.0f) * (f32)(s32)game_rand())) - turn_unit));
                }
                render_matrix_set_identity(matrix);
                render_matrix_rotate_yxz(matrix, angles[0], angles[1], angles[2]);
                render_matrix_transform_point(matrix, trail_arc_bend_vector, &delta);
                delta.x *= bend;
                delta.y *= bend;
                delta.z *= bend;
                cursor->position_00.x += delta.x;
                cursor->position_00.y += delta.y;
                cursor->position_00.z += delta.z;
            }
            if (0.0f != twist) {
                offset = 0.01f * (twist * ((1.0f / 32768.0f) * (f32)(s32)game_rand()));
                render_matrix_set_identity(matrix);
                local.z = half_step * offset;
                turn_x = (s32)((65536.0f / 360.0f) * (360.0f * ((1.0f / 32768.0f) * (f32)(s32)game_rand())));
                turn_y = (s32)((65536.0f / 360.0f) * (360.0f * ((1.0f / 32768.0f) * (f32)(s32)game_rand())));
                render_matrix_rotate_zyx(matrix, turn_x, turn_y, 0);
                render_matrix_transform_point(matrix, &local, &delta);
                cursor->position_00.x += delta.x;
                cursor->position_00.y += delta.y;
                cursor->position_00.z += delta.z;
            }
        }
        cursor = cursor->next_10;
        index++;
    }
}

