typedef signed int s32;
typedef float f32;

typedef struct ShipOwnerUpdateFrameCountState {
    s32 count;
} ShipOwnerUpdateFrameCountState;

typedef struct ShipOwnerUpdateFrameCallback {
    char pad_0[0x4];
    void *arg;
    void (*callback)(void *);
} ShipOwnerUpdateFrameCallback;

extern s32 ship_resource_slots_refresh(void);
extern void ship_party_average_position(s32 index);
extern void ship_motion_channel_retarget(void *state, s32 arg1, s32 arg2, s32 index);
extern void ship_route_reset_frame_state(void);
extern void ship_records_clear_pending_flags(void);
extern void ship_subsystem_hook_empty(void);

extern ShipOwnerUpdateFrameCountState *ship_selected_route;
extern void *ship_lane_table;
extern s32 ship_round_counter;
extern s32 ship_rounds_per_turn;
extern f32 ship_battle_clock;
extern s32 ship_round_start_clock;
extern s32 ship_round_phase;
extern ShipOwnerUpdateFrameCallback *route_owners[2];

/*
 * Per-frame ship-battle owner update (called by ship_route_timeline_frame): retargets the
 * motion channels after a cell change, publishes progress globals, runs
 * both owners' registered callbacks and the fixed per-frame helpers.
 */
void ship_owner_update_frame(void) {
    s32 count0;
    s32 index0;
    s32 count1;
    s32 index1;
    ShipOwnerUpdateFrameCallback *callback;

    if (ship_resource_slots_refresh() == 1) {
        ship_party_average_position(0);
        ship_party_average_position(1);

        if (ship_selected_route != 0) {
            count0 = ship_selected_route->count;
            for (index0 = 0; index0 < count0; index0++) {
                ship_motion_channel_retarget(ship_lane_table, 0, 1, index0);
            }
        }

        if (ship_selected_route != 0) {
            count1 = ship_selected_route->count;
            for (index1 = 0; index1 < count1; index1++) {
                ship_motion_channel_retarget(ship_lane_table, 1, 0, index1);
            }
        }
    }

    ship_round_start_clock = (s32)ship_battle_clock;
    /* ship_rounds_per_turn counts story flags 0x408..0x40D and may be 0. */
    ship_round_phase = ship_round_counter % ship_rounds_per_turn;

    /* Owner +0x08 is the callback and +0x04 its argument (ship_route_owner_register). */
    callback = route_owners[0];
    if (callback->callback != 0) {
        callback->callback(callback->arg);
    }

    callback = route_owners[1];
    if (callback->callback != 0) {
        callback->callback(callback->arg);
    }

    ship_route_reset_frame_state();
    ship_records_clear_pending_flags();
    ship_subsystem_hook_empty();
}
