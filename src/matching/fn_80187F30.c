typedef signed char s8;
typedef signed int s32;

typedef struct Fn80187F30Object {
    unsigned char pad00[0x1C];
    s32 firstIndex;
    s32 secondIndex;
} Fn80187F30Object;

typedef struct Fn80187F30State {
    Fn80187F30Object *object;
    s8 index;
} Fn80187F30State;

extern s8 moon_stones_owned_mask(void);

void command_row_bind_selection_record(Fn80187F30State *state, Fn80187F30Object *object) {
    state->index = moon_stones_owned_mask();
    state->object = object;
    state->object->firstIndex = state->index;
    state->object->secondIndex = state->index;
}
