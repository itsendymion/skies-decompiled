typedef int s32;
typedef float f32;

typedef struct {
    char pad_0[0x8];
    s32 value_8; /* current entry's start word */
} ShipWeightedStateBoundaryTestState;

extern f32 lbl_8034A380;
extern f32 ship_battle_clock;
extern s32 ship_round_counter;
extern s32 ship_rounds_per_turn;
extern void *ship_selected_route;
extern ShipWeightedStateBoundaryTestState *ship_route_entry;

/* Weighted-state boundary test for ship_route_commit_selection: non-zero when the clock is
   0 or at the current entry's start; 2 on multiples of ship_rounds_per_turn. */
s32 ship_weighted_state_boundary_test(void) {
    if (lbl_8034A380 == ship_battle_clock) { /* clock == 0.0f */
        return !(ship_round_counter % ship_rounds_per_turn) + 1;
    }

    if (ship_selected_route != 0 && ship_battle_clock == (f32)ship_route_entry->value_8) {
        return !(ship_round_counter % ship_rounds_per_turn) + 1;
    }

    return 0;
}
