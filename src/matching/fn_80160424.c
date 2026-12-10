typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80160424Vector Fn80160424Vector;
typedef struct Fn80160424Pair Fn80160424Pair;
typedef struct Fn80160424State Fn80160424State;

struct Fn80160424Vector {
    f32 x;
    f32 y;
    f32 z;
};

struct Fn80160424Pair {
    Fn80160424Vector *first;
    Fn80160424Vector *second;
};

struct Fn80160424State {
    u32 count;
    u32 index;
    s32 *times;
    Fn80160424Vector **first;
    Fn80160424Pair *second;
};

extern const f32 lbl_8034AA80;

extern f32 easing_ratio(f32 value, f32 duration, s32 mode);
extern void bezier_cubic_evaluate(f32 first, f32 second,
                        Fn80160424Vector *a,
                        Fn80160424Vector *b,
                        Fn80160424Vector *c,
                        Fn80160424Vector *d,
                        Fn80160424Vector *out);

s32 keyed_path_sample_eased(Fn80160424State *state,
                Fn80160424Vector *out,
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
