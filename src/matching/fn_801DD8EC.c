typedef signed short s16;
typedef signed int s32;

typedef struct Fn801DD8ECEntry {
    s16 value;
    s16 duration;
} Fn801DD8ECEntry;

typedef struct Fn801DD8ECState {
    s16 value;
    s16 count;
    const Fn801DD8ECEntry *entries;
    s32 elapsed;
    s16 index;
    s16 duration;
} Fn801DD8ECState;

#define FN801DD8EC_DIRECTION(state) \
    (*(s16 *)((char *)(state) + 0x12))

void keyframe_animation_start(
    Fn801DD8ECState *state,
    const Fn801DD8ECEntry *entries,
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
