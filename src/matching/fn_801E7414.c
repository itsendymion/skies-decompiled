typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ActorNoteSelectedChangeState {
    u8 pad_000[0xE8];
    u32 current;
    u8 pad_0EC[4];
    u32 previous;
    u8 pad_0F4[0x98];
    f32 value;
    u8 pad_190[8];
    u32 changed;
    u32 value_was_current;
    f32 target;
    f32 prior_target;
} ActorNoteSelectedChangeState;

extern const f32 lbl_8034BFF0;
extern u32 route_chain_list_word(ActorNoteSelectedChangeState* state, u32 selector);

void actor_note_selected_change(u32 selector, ActorNoteSelectedChangeState* state) {
    u32 current;

    current = route_chain_list_word(state, selector);
    state->changed = 0;

    if (current != state->current) {
        state->previous = state->current;
        state->current = current;

        if (state->target == state->value) {
            state->value_was_current = 1;
        } else {
            state->value_was_current = 0;
        }

        state->target = state->value;
        state->value = lbl_8034BFF0;
        state->prior_target = lbl_8034BFF0;
    }
}
