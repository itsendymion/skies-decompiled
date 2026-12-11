typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct KeyedPathSampleVector KeyedPathSampleVector;
typedef struct KeyedPathSamplePair KeyedPathSamplePair;
typedef struct KeyedPathSampleState KeyedPathSampleState;

struct KeyedPathSampleVector {
    f32 x;
    f32 y;
    f32 z;
};

struct KeyedPathSamplePair {
    KeyedPathSampleVector *first;
    KeyedPathSampleVector *second;
};

struct KeyedPathSampleState {
    u32 count;
    u32 index;
    s32 *times;
    KeyedPathSampleVector **first;
    KeyedPathSamplePair *second;
};

extern void bezier_cubic_evaluate(f32 first, f32 second,
                        KeyedPathSampleVector *a,
                        KeyedPathSampleVector *b,
                        KeyedPathSampleVector *c,
                        KeyedPathSampleVector *d,
                        KeyedPathSampleVector *out);

s32 keyed_path_sample(KeyedPathSampleState *state, s32 time,
                KeyedPathSampleVector *out) {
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
