typedef signed char s8;
typedef unsigned char u8;

typedef struct Fn80199F58State {
    u8 pad_00[0x94];
    void *first_94;
    void *second_98;
    s8 active_9C;
    u8 pad_9D[3];
    void *first_A0;
    void *second_A4;
    s8 active_A8;
    u8 pad_A9[3];
    void *first_AC;
    void *second_B0;
    s8 active_B4;
    u8 pad_B5[7];
    void *tail_BC;
} Fn80199F58State;

extern void arena_free_list0_clone(void *resource);

void menu_node_free_record(Fn80199F58State *state) {
    if (state->tail_BC != 0) {
        arena_free_list0_clone(state->tail_BC);
    }
    if (state->active_9C > 0) {
        state->active_9C = 0;
        arena_free_list0_clone(state->first_94);
        arena_free_list0_clone(state->second_98);
    }
    if (state->active_A8 > 0) {
        state->active_A8 = 0;
        arena_free_list0_clone(state->first_A0);
        arena_free_list0_clone(state->second_A4);
    }
    if (state->active_B4 > 0) {
        state->active_B4 = 0;
        arena_free_list0_clone(state->first_AC);
        arena_free_list0_clone(state->second_B0);
    }
}
