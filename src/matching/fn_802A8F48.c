typedef unsigned int u32;

typedef struct StateLike {
    u32 word0;
    u32 word4;
    u32 word8;
    u32 wordC;
    u32 word10;
    float value14;
    u32 word18;
    u32 word1C;
} StateLike;

extern StateLike *shape_dispatch;

void shape_morph_model(void *arg0, void *arg1);

static inline u32 add_step(u32 step, u32 first) {
    return first + step;
}

void shape_morph_and_step(void *arg0, void *arg1) {
    StateLike *state;
    u32 zero;
    u32 first;
    u32 step;
    u32 value;

    shape_morph_model(arg0, arg1);
    state = shape_dispatch;
    zero = 0;
    first = state->word0;
    step = state->word8;
    value = add_step(step, first);
    state->word0 = value;
    shape_dispatch->wordC = value;
    state = shape_dispatch;
    state->word10 = value + state->word4;
    shape_dispatch->word1C = zero;
}
