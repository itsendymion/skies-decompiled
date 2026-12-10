typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80114C84Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn80114C84Vec3;

typedef struct Fn80114C84Triangle {
    Fn80114C84Vec3 points[3];
} Fn80114C84Triangle;

typedef struct Fn80114C84State {
    Fn80114C84Triangle triangle_00;
    u8 pad_24[4];
    u32 key_28;
    s16 pool_index_2C;
    s16 resource_index_2E;
    u16 flags_30;
    u16 pad_32;
} Fn80114C84State;

typedef s32 (*Fn80114C84Callback)(s32 hit, Fn80114C84Vec3 *probe, f32 y, Fn80114C84State *state);

extern f32 math_signed_sqrt(f32 value);
extern s32 ground_floor_position(Fn80114C84Vec3 *position, Fn80114C84State *state);
extern s32 triangle_move_crossed_edge(Fn80114C84Vec3 *result, Fn80114C84Vec3 *start, Fn80114C84Vec3 *end, Fn80114C84Vec3 points[3]);
extern void triangle_edge_segment(Fn80114C84State *state, s32 index, Fn80114C84Vec3 *points);

static inline void fn_80114C84_copy(Fn80114C84Vec3 *to, Fn80114C84Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

s32 collision_push_scan_core(Fn80114C84Vec3 *out, Fn80114C84Vec3 *start, Fn80114C84Vec3 *end, Fn80114C84State *record,
                Fn80114C84Callback accept, Fn80114C84Callback accept_back)
{
    Fn80114C84Vec3 probe;
    Fn80114C84Vec3 position;
    Fn80114C84State state;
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
