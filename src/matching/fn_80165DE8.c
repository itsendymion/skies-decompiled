typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn80165DE8Vector Fn80165DE8Vector;
typedef struct Fn80165DE8Pair Fn80165DE8Pair;
typedef struct Fn80165DE8State Fn80165DE8State;

struct Fn80165DE8Vector {
    f32 x;
    f32 y;
    f32 z;
};

struct Fn80165DE8Pair {
    Fn80165DE8Vector *first;
    Fn80165DE8Vector *second;
};

struct Fn80165DE8State {
    u32 count;
    u32 index;
    s32 *times;
    Fn80165DE8Vector **first;
    Fn80165DE8Pair *second;
};

extern void bezier_cubic_evaluate(f32 first, f32 second,
                        Fn80165DE8Vector *a,
                        Fn80165DE8Vector *b,
                        Fn80165DE8Vector *c,
                        Fn80165DE8Vector *d,
                        Fn80165DE8Vector *out);

s32 keyed_path_sample(Fn80165DE8State *state, s32 time,
                Fn80165DE8Vector *out) {
    u32 index;
    u32 end;

    if (time < 0) {
        return -1;
    }
    if (state == 0) {
        return -1;
    }

    end = state->count - 1;
    index = 0;
    for (; index < end; index++) {
        if (time <= state->times[index]) {
            break;
        }
        time -= state->times[index];
    }

    if (index >= end) {
        return -1;
    }

    bezier_cubic_evaluate((f32)time,
                (f32)state->times[index],
                state->first[index],
                state->second[index].first,
                state->second[index].second,
                state->first[index + 1],
                out);
    return index;
}
