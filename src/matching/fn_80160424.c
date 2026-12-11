typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct KeyedPathSampleEasedVector KeyedPathSampleEasedVector;
typedef struct KeyedPathSampleEasedPair KeyedPathSampleEasedPair;
typedef struct KeyedPathSampleEasedState KeyedPathSampleEasedState;

struct KeyedPathSampleEasedVector {
    f32 x;
    f32 y;
    f32 z;
};

struct KeyedPathSampleEasedPair {
    KeyedPathSampleEasedVector *first;
    KeyedPathSampleEasedVector *second;
};

struct KeyedPathSampleEasedState {
    u32 count;
    u32 index;
    s32 *times;
    KeyedPathSampleEasedVector **first;
    KeyedPathSampleEasedPair *second;
};

extern const f32 lbl_8034AA80;

extern f32 easing_ratio(f32 value, f32 duration, s32 mode);
extern void bezier_cubic_evaluate(f32 first, f32 second,
                        KeyedPathSampleEasedVector *a,
                        KeyedPathSampleEasedVector *b,
                        KeyedPathSampleEasedVector *c,
                        KeyedPathSampleEasedVector *d,
                        KeyedPathSampleEasedVector *out);

s32 keyed_path_sample_eased(KeyedPathSampleEasedState *state,
                KeyedPathSampleEasedVector *out,
                f32 time,
                s32 mode) {
    u32 index;
    u32 end;

    if (time < lbl_8034AA80) {
        return -1;
    }
    if (state == 0) {
        return -1;
    }

    end = state->count - 1;
    index = 0;
    for (; index < end; index++) {
        if (time <= (f32)state->times[index]) {
            break;
        }
        time -= (f32)state->times[index];
    }

    if (index >= end) {
        return -1;
    }

    time = easing_ratio(time, (f32)state->times[index], mode);
    bezier_cubic_evaluate(time,
                (f32)state->times[index],
                state->first[index],
                state->second[index].first,
                state->second[index].second,
                state->first[index + 1],
                out);
    return index;
}
