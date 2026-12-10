typedef unsigned int size_t;

typedef struct {
    int field_0;
    int field_4;
    int field_8;
    void *field_C;
    char field_10[0x80];
} State80155F80;

extern State80155F80 *ship_multi_se_state;

extern State80155F80 *arena_allocate_counted_flagged_list0(int heap, int size);
extern void *memset(void *dest, int value, size_t count);

/*
 * Allocates the 0x90-byte sound bank state and invalidates the cached
 * group/number (-1) so the first ship_sound_bank_select call always loads.
 */
void ship_sound_bank_allocate_state(void) {
    State80155F80 *state;

    ship_multi_se_state = arena_allocate_counted_flagged_list0(1, 0x90);
    memset(ship_multi_se_state, 0, 0x90);

    state = ship_multi_se_state;
    state->field_4 = -1;
    state->field_0 = -1;
    state->field_8 = 0;
}
