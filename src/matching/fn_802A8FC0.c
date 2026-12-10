typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Input {
    u32 word0;
    u32 word4;
    u16 half8;
    u16 halfA;
} Input;

typedef struct StateRecord {
    u32 word0;
    u32 word4;
    u32 word8;
    u32 wordC;
    u32 word10;
    f32 value14;
    u32 word18;
    u32 word1C;
    u32 field20;
} StateRecord;

extern StateRecord *shape_dispatch;

static inline void finish_state(u32 zero)
{
    StateRecord *state;
    u32 first;

    state = shape_dispatch;
    first = state->word0;
    state->wordC = first;
    state = shape_dispatch;
    state->word10 = first + state->word4;
    shape_dispatch->word1C = zero;
}

void shape_setup_record(Input *input, f32 value)
{
    StateRecord *state;
    u32 zero;
    u32 step;

    zero = 0;

    state = shape_dispatch;
    state->word0 = input->word0;
    shape_dispatch->word18 = input->word4;
    shape_dispatch->value14 = value;
    shape_dispatch->word1C = zero;
    shape_dispatch->field20 = input->half8;
    step = (input->halfA & ~0xC0) * 4;
    shape_dispatch->word4 = step;
    shape_dispatch->word8 = step + step;
    finish_state(zero);
}
