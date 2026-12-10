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

extern StateLike * shape_dispatch;

void shape_step_past_node(void) {
    StateLike *state;
    u32 zero;
    u32 value;

    state = shape_dispatch;
    zero = 0;
    value = state->word0;
    value += state->word8;
    state->word0 = value;
    shape_dispatch->wordC = value;
    state = shape_dispatch;
    state->word10 = value + state->word4;
    shape_dispatch->word1C = zero;
}
