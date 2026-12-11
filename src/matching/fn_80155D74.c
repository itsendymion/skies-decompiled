typedef struct {
    char pad[0xC];
    void *field_C;
} ShipMultiSeStopState;

extern ShipMultiSeStopState *ship_multi_se_state;
extern void sound_request_stop_by_id(void *);

/* Stops and clears the multi-SE handle (ship_multi_se_state->field_C). */
void ship_multi_se_stop(void) {
    ShipMultiSeStopState *state = ship_multi_se_state;
    void *field_C = state->field_C;

    if (field_C != 0) {
        sound_request_stop_by_id(field_C);
        state->field_C = 0;
    }
}
