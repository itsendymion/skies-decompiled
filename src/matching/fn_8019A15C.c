typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Pair {
    float first_00;
    float second_04;
} Pair;

typedef struct State {
    float field_00;
    float field_04;
    u32 field_08;
    u32 field_0C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u32* first_words_20;
    Pair* first_pairs_24;
    s8 first_count_28;
    u8 field_29[3];
    u32* third_words_2C;
    Pair* third_pairs_30;
    s8 third_count_34;
    u8 field_35[3];
    u32* second_words_38;
    Pair* second_pairs_3C;
    s8 second_count_40;
} State;

extern void* arena_allocate_tracked(u32 size);

void menu_draw_state_allocate_layers(State* state, s8 first, s8 second, s8 third)
{
    state->first_count_28 = first;
    if (first > 0) {
        state->first_words_20 = arena_allocate_tracked(first * 4);
        state->first_pairs_24 = arena_allocate_tracked(first * 8);
    }

    state->third_count_34 = third;
    if (third > 0) {
        state->third_words_2C = arena_allocate_tracked(third * 4);
        state->third_pairs_30 = arena_allocate_tracked(third * 8);
    }

    state->second_count_40 = second;
    if (second > 0) {
        state->second_words_38 = arena_allocate_tracked(second * 4);
        state->second_pairs_3C = arena_allocate_tracked(second * 8);
    }
}
