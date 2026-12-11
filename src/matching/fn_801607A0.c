typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct SplinePathBuildVector {
    f32 x;
    f32 y;
    f32 z;
} SplinePathBuildVector;

typedef struct SplinePathBuildRecord {
    f32 x;
    f32 y;
    f32 z;
    u32 pad_0C[3];
    f32 value_18;
    u32 pad_1C[5];
} SplinePathBuildRecord;

typedef struct SplinePathBuildState {
    u32 count;
    u32 pad_04;
    s32 *values;
    SplinePathBuildVector **points;
    SplinePathBuildVector **outputs;
} SplinePathBuildState;

extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void bezier_handles_from_points(s32 count,
                        SplinePathBuildVector **points,
                        SplinePathBuildVector **outputs);

SplinePathBuildState *spline_path_build(s32 count,
                             SplinePathBuildRecord *records,
                             SplinePathBuildVector *initial)
{
    SplinePathBuildState *state;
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
        state->values[i] = (s32)records[i].value_18;
        state->points[i + 1]->x = records[i].x;
        state->points[i + 1]->z = records[i].z;
        state->points[i + 1]->y = records[i].y;
    }

    bezier_handles_from_points(state->count, state->points, state->outputs);
    return state;
}
