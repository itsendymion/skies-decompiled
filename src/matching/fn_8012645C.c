typedef unsigned char u8;

typedef struct ShipSelectorRouteCallbackInner {
    u8 pad_00[4];
    u8 *field_04;
} ShipSelectorRouteCallbackInner;

typedef struct ShipSelectorRouteCallbackState {
    u8 pad_000[0x23C];
    ShipSelectorRouteCallbackInner *inner_23C;
} ShipSelectorRouteCallbackState;

extern void ship_record_reset(void *arg);
extern void ship_selector_update_work_record(ShipSelectorRouteCallbackState *state);

void ship_selector_route_callback(ShipSelectorRouteCallbackState *state) {
    if (state->inner_23C != 0) {
        ship_record_reset(state->inner_23C->field_04 + 0x80);
        ship_selector_update_work_record(state);
    }
}
