typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Pair {
    float first_00;
    float second_04;
} Pair;

typedef struct State {
    char pad_00[0x20];
    u32* first_words_20;
    Pair* first_pairs_24;
    char pad_28[4];
    u32* third_words_2C;
    Pair* third_pairs_30;
    char pad_34[4];
    u32* second_words_38;
    Pair* second_pairs_3C;
    char pad_40[4];
} State;

u32 menu_draw_state_set_layer_entry(State* state, s8 index, u32 value, s16 first, s16 second, s8 mode)
{
    switch (mode) {
    case 0:
        state->first_words_20[index] = value;
        state->first_pairs_24[index].first_00 = first;
        state->first_pairs_24[index].second_04 = second;
        break;
    case 1:
        state->third_words_2C[index] = value;
        state->third_pairs_30[index].first_00 = first;
        state->third_pairs_30[index].second_04 = second;
        break;
    case 2:
        state->second_words_38[index] = value;
        state->second_pairs_3C[index].first_00 = first;
        state->second_pairs_3C[index].second_04 = second;
        break;
    }
    return value;
}
