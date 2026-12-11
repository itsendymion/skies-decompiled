typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct CameraProbeMarchVec3 {
    f32 x;
    f32 y;
    f32 z;
} CameraProbeMarchVec3;

typedef struct CameraProbeMarchSegment {
    CameraProbeMarchVec3 start;
    CameraProbeMarchVec3 end;
} CameraProbeMarchSegment;

typedef struct CameraProbeMarchCollision {
    u32 words[9];
    u16 flags;
    u8 pad_26[2];
    u32 owner_28;
    s16 first_2C;
    s16 second_2E;
    s16 mode_30;
    u8 pad_32[2];
} CameraProbeMarchCollision;

typedef struct CameraProbeMarchContext {
    CameraProbeMarchVec3 origin_00;
    u8 pad_0C[0x14];
    u32 owner_20;
    CameraProbeMarchVec3 target_24;
} CameraProbeMarchContext;

extern const f32 lbl_80348B58;
extern const f32 lbl_80348B80;

extern f32 math_signed_sqrt(f32 value);
extern s32 ground_floor_position(CameraProbeMarchVec3 *position, CameraProbeMarchCollision *collision);
extern s32 triangle_move_crossing_with_slide(CameraProbeMarchVec3 *point, CameraProbeMarchVec3 *target, CameraProbeMarchContext *context, CameraProbeMarchCollision *collision);
extern void triangle_edge_segment(CameraProbeMarchSegment *segment, s32 index, void *points);

s32 camera_probe_march(CameraProbeMarchVec3 *out, CameraProbeMarchSegment *segment, CameraProbeMarchContext *context)
{
    CameraProbeMarchVec3 position;
    CameraProbeMarchVec3 point;
    CameraProbeMarchCollision collision;
    f32 step_x;
    f32 step_y;
    f32 step_z;
    f32 one;
    f32 zero;
    f32 length;
    f32 dot;
    f32 dx;
    f32 dz;
    s32 count;
    s32 index;
    s32 hit;

    count = 6;
    step_x = (context->target_24.x - context->origin_00.x) / 6.0f;
    step_y = (context->target_24.y - context->origin_00.y) / 6.0f;
    step_z = (context->target_24.z - context->origin_00.z) / 6.0f;
    length = step_x * step_x + step_z * step_z;
    if (lbl_80348B80 < length) {
        length = math_signed_sqrt(length);
        step_x /= length;
        step_y /= length;
        step_z /= length;
    }
    collision.owner_28 = context->owner_20;
    collision.second_2E = -1;
    collision.first_2C = -1;
    collision.mode_30 = 1;
    position.x = context->origin_00.x;
    point.x = context->origin_00.x;
    position.y = context->origin_00.y;
    point.y = context->origin_00.y;
    position.z = context->origin_00.z;
    point.z = context->origin_00.z;
    position.y = position.y + lbl_80348B80;
    hit = ground_floor_position(&position, &collision);
    if (hit != 0 && (collision.flags & 0x1800) == 0x1800) {
        hit = 0;
    }
    if (hit != 0) {
        zero = lbl_80348B58;
        one = lbl_80348B80;
        do {
            index = triangle_move_crossing_with_slide(&point, &context->target_24, context, &collision);
            if (index < 0) {
                point.x = point.x + step_x;
                position.x = point.x;
                point.y = point.y + step_y;
                position.y = point.y;
                point.z = point.z + step_z;
                position.z = point.z;
            } else {
                triangle_edge_segment(segment, index, &collision);
                position.x = point.x + step_x;
                position.y = point.y + step_y;
                position.z = point.z + step_z;
            }
            dx = position.x - context->target_24.x;
        dz = position.z - context->target_24.z;
        dot = dx * step_x + dz * step_z;
            if (zero <= dot) {
                break;
            }
            collision.owner_28 = context->owner_20;
            collision.second_2E = -1;
            collision.first_2C = -1;
            position.y = position.y + one;
            hit = ground_floor_position(&position, &collision);
            if (hit != 0 && (collision.flags & 0x1800) == 0x1800) {
                hit = 0;
            }
            if (hit == 0) {
                break;
            }
        } while (--count > 0);
        if (count != 0 && index >= 0) {
            out->x = point.x;
            out->y = point.y;
            out->z = point.z;
            return 1;
        }
        return 0;
    }
    return 0;
}
