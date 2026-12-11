typedef signed short s16;
typedef signed int s32;

typedef struct KeyframeAnimationStartEntry {
    s16 value;
    s16 duration;
} KeyframeAnimationStartEntry;

typedef struct KeyframeAnimationStartState {
    s16 value;
    s16 count;
    const KeyframeAnimationStartEntry *entries;
    s32 elapsed;
    s16 index;
    s16 duration;
} KeyframeAnimationStartState;

#define FN801DD8EC_DIRECTION(state) \
    (*(s16 *)((char *)(state) + 0x12))

void keyframe_animation_start(
    KeyframeAnimationStartState *state,
    const KeyframeAnimationStartEntry *entries,
    s32 count,
    s32 direction
) {
    s32 index;

    if (entries != 0 && count > 0) {
        state->entries = entries;
        state->count = count;
        FN801DD8EC_DIRECTION(state) = direction;
        state->elapsed = 0;
        if (direction >= 0) {
            index = 0;
        } else {
            index = state->count - 1;
        }
        state->index = index;
        state->value = entries[state->index].value;
        state->duration = entries[state->index].duration;
    } else {
        state->value = 0;
    }
}
