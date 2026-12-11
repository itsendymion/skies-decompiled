typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct SplinePathBuildTwinVector {
    f32 x;
    f32 y;
    f32 z;
} SplinePathBuildTwinVector;

typedef struct SplinePathBuildTwinRecord {
    f32 x;
    f32 y;
    f32 z;
    u32 pad_0C[3];
    f32 value_18;
    u32 pad_1C[5];
} SplinePathBuildTwinRecord;

typedef struct SplinePathBuildTwinState {
    u32 count;
    u32 pad_04;
    s32 *values;
    SplinePathBuildTwinVector **points;
    SplinePathBuildTwinVector **outputs;
} SplinePathBuildTwinState;

extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern f32 math_signed_sqrt(f32 value);
extern void bezier_handles_from_points(s32 count,
                        SplinePathBuildTwinVector **points,
                        SplinePathBuildTwinVector **outputs);
extern const f32 lbl_8034AAE8;
extern const f32 lbl_8034AAEC;

#pragma fp_contract on
SplinePathBuildTwinState *spline_path_build_twin(s32 count,
                             SplinePathBuildTwinRecord *records,
                             SplinePathBuildTwinVector *initial)
{
    SplinePathBuildTwinState *state;
    u32 i;

    if (count <= 0) {
        return 0;
    }

    state = arena_allocate_counted_list0(1, 0x1C);
    if (state == 0) {
        return 0;
    }

    state->count = count + 1;
    state->points = arena_allocate_counted_list0(1, state->count * 4);
    state->outputs = arena_allocate_counted_list0(1, state->count * 8);
    state->values = arena_allocate_counted_list0(1, state->count * 4);

    state->points[0] = arena_allocate_counted_list0(1, 12);
    state->points[0]->x = initial->x;
    state->points[0]->y = initial->y;
    state->points[0]->z = initial->z;

    for (i = 0; i < state->count - 1; i++) {
        state->points[i + 1] = arena_allocate_counted_list0(1, 12);
        state->outputs[2 * i] = arena_allocate_counted_list0(1, 12);
        state->outputs[2 * i + 1] = arena_allocate_counted_list0(1, 12);

        state->points[i + 1]->x = records[i].x;
        state->points[i + 1]->y = records[i].y;
        state->points[i + 1]->z = records[i].z;
    }

    for (i = 0; i < state->count - 1; i++) {
        SplinePathBuildTwinVector *first = state->points[i + 1];
        SplinePathBuildTwinVector *second = state->points[i];
        f32 speed = records[i].value_18;
        f32 dx = first->x - second->x;
        f32 dy = first->y - second->y;
        f32 dz = first->z - second->z;
        f32 distance;

        if (lbl_8034AAEC == speed) {
            speed = lbl_8034AAE8;
        }
        distance = math_signed_sqrt((dx * dx) + (dy * dy) + (dz * dz));
        state->values[i] = (s32)(distance / speed);
    }

    bezier_handles_from_points(state->count, state->points, state->outputs);
    return state;
}
#pragma fp_contract reset
