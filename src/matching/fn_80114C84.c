typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct CollisionPushScanCoreVec3 {
    f32 x;
    f32 y;
    f32 z;
} CollisionPushScanCoreVec3;

typedef struct CollisionPushScanCoreTriangle {
    CollisionPushScanCoreVec3 points[3];
} CollisionPushScanCoreTriangle;

typedef struct CollisionPushScanCoreState {
    CollisionPushScanCoreTriangle triangle_00;
    u8 pad_24[4];
    u32 key_28;
    s16 pool_index_2C;
    s16 resource_index_2E;
    u16 flags_30;
    u16 pad_32;
} CollisionPushScanCoreState;

typedef s32 (*Fn80114C84Callback)(s32 hit, CollisionPushScanCoreVec3 *probe, f32 y, CollisionPushScanCoreState *state);

extern f32 math_signed_sqrt(f32 value);
extern s32 ground_floor_position(CollisionPushScanCoreVec3 *position, CollisionPushScanCoreState *state);
extern s32 triangle_move_crossed_edge(CollisionPushScanCoreVec3 *result, CollisionPushScanCoreVec3 *start, CollisionPushScanCoreVec3 *end, CollisionPushScanCoreVec3 points[3]);
extern void triangle_edge_segment(CollisionPushScanCoreState *state, s32 index, CollisionPushScanCoreVec3 *points);

static inline void fn_80114C84_copy(CollisionPushScanCoreVec3 *to, CollisionPushScanCoreVec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

s32 collision_push_scan_core(CollisionPushScanCoreVec3 *out, CollisionPushScanCoreVec3 *start, CollisionPushScanCoreVec3 *end, CollisionPushScanCoreState *record,
                Fn80114C84Callback accept, Fn80114C84Callback accept_back)
{
    CollisionPushScanCoreVec3 probe;
    CollisionPushScanCoreVec3 position;
    CollisionPushScanCoreState state;
    s32 hit;
    s32 count;
    s32 index;
    f32 dx;
    f32 dz;
    f32 length;
    f32 limit;
    f32 ex;
    f32 ez;

    state.key_28 = record->key_28;
    state.pool_index_2C = record->pool_index_2C;
    state.resource_index_2E = record->resource_index_2E;
    state.flags_30 = record->flags_30;
    probe.x = end->x;
    position.x = probe.x;
    probe.y = end->y;
    position.y = probe.y;
    probe.z = end->z;
    position.z = probe.z;
    hit = ground_floor_position(&probe, &state);
    if (accept(hit, &probe, start->y, &state) == 0) {
        return 0;
    }

    count = 5;
    dx = (end->x - start->x) / 5.0f;
    dz = (end->z - start->z) / 5.0f;
    length = dx * dx + dz * dz;
    if (1.0f < length) {
        length = math_signed_sqrt(length);
        dx /= length;
        dz /= length;
    }

    if (hit != 0) {
        if (state.key_28 == record->key_28) {
            dx = -dx;
            limit = 0.0f;
            dz = -dz;
            do {
                index = triangle_move_crossed_edge(&position, start, end, state.triangle_00.points);
                triangle_edge_segment(record, index, state.triangle_00.points);
                probe.x = position.x + dx;
                probe.y = start->y;
                probe.z = position.z + dz;
                ez = probe.z - start->z;
                ex = probe.x - start->x;
                if (limit <= ex * dx + ez * dz) {
                    break;
                }
                state.key_28 = record->key_28;
                state.pool_index_2C = record->pool_index_2C;
                state.resource_index_2E = record->resource_index_2E;
                state.flags_30 = record->flags_30;
                hit = ground_floor_position(&probe, &state);
                if (accept_back(hit, &probe, start->y, &state) != 0) {
                    break;
                }
            } while (--count > 0);
        } else {
            limit = 0.0f;
            state.triangle_00.points[0] = record->triangle_00.points[0];
            state.triangle_00.points[1] = record->triangle_00.points[1];
            state.triangle_00.points[2] = record->triangle_00.points[2];
            do {
                index = triangle_move_crossed_edge(&position, end, start, state.triangle_00.points);
                triangle_edge_segment(record, index, state.triangle_00.points);
                probe.x = position.x + dx;
                probe.y = start->y;
                probe.z = position.z + dz;
                ez = probe.z - end->z;
                ex = probe.x - end->x;
                if (limit <= ex * dx + ez * dz) {
                    break;
                }
                state.key_28 = record->key_28;
                state.pool_index_2C = record->pool_index_2C;
                state.resource_index_2E = record->resource_index_2E;
                state.flags_30 = record->flags_30;
                hit = ground_floor_position(&probe, &state);
                if (accept(hit, &probe, start->y, &state) != 0) {
                    break;
                }
            } while (--count > 0);
        }
    } else {
        limit = 0.0f;
        state.triangle_00.points[0] = record->triangle_00.points[0];
        state.triangle_00.points[1] = record->triangle_00.points[1];
        state.triangle_00.points[2] = record->triangle_00.points[2];
        do {
            index = triangle_move_crossed_edge(&position, end, start, state.triangle_00.points);
            triangle_edge_segment(record, index, state.triangle_00.points);
            probe.x = position.x + dx;
            probe.y = start->y;
            probe.z = position.z + dz;
            ez = probe.z - end->z;
            ex = probe.x - end->x;
            if (limit <= ex * dx + ez * dz) {
                break;
            }
            state.key_28 = record->key_28;
            state.pool_index_2C = record->pool_index_2C;
            state.resource_index_2E = record->resource_index_2E;
            state.flags_30 = record->flags_30;
            hit = ground_floor_position(&probe, &state);
            if (accept(hit, &probe, start->y, &state) != 0) {
                break;
            }
        } while (--count > 0);
    }
    if (count != 0) {
        fn_80114C84_copy(out, &position);
        return 1;
    }
    return 0;
}
