typedef signed short s16;

typedef struct Entry {
    s16 value;
    s16 delay;
} Entry;

typedef struct AnimState {
    s16 value;
    s16 count;
    Entry *entries;
    int changed;
    s16 index;
    s16 delay;
    s16 field_10;
    s16 step;
} AnimState;

void keyframe_animation_advance(AnimState *state) {
    s16 delay;
    Entry *entries;

    entries = state->entries;
    if (entries == 0) {
        return;
    }

    state->delay--;
    if (state->delay > 0) {
        return;
    }

    state->index += state->step;
    if (state->index < 0) {
        state->index = state->count - 1;
        state->changed = 1;
    } else if (state->count <= state->index) {
        state->index = 0;
        state->changed = 1;
    }

    entries = &entries[state->index];
    state->value = entries->value;
    delay = entries->delay;
    state->delay = delay;
    if (delay >= 0) {
        return;
    }

    if (entries->delay == -2) {
        state->step = 0;
        if (state->index > 0) {
            state->index--;
        }
    } else if (state->step < 0) {
        state->index = state->count - 1;
    } else {
        state->index = 0;
    }

    entries = &state->entries[state->index];
    state->value = entries->value;
    state->delay = entries->delay;
    state->changed = 1;
}
