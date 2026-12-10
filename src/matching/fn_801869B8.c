typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn801869B8Pair {
    s32 first;
    s32 second;
} Fn801869B8Pair;

typedef struct Fn801869B8State {
    Fn801869B8Pair entries[11];
    u32 mask_first;
    u32 mask_second;
} Fn801869B8State;

void skill_table_copy_pairs(Fn801869B8State *state, Fn801869B8Pair *source) {
    s32 i;
    u32 bit;

    state->mask_first = 0;
    state->mask_second = 0;
    for (i = 0; i < 11; i++) {
        bit = 1u << i;
        state->entries[i].first = source[i].first;
        if (source[i].first != -1) {
            state->mask_first |= bit;
            if (source[i].second != -1) {
                state->mask_second |= bit;
            }
        }
        state->entries[i].second = source[i].second;
        if (source[i].first != -1) {
            state->mask_first |= bit;
            if (source[i].second != -1) {
                state->mask_second |= bit;
            }
        }
    }
}
