typedef unsigned char u8;

typedef struct Fn8012645CInner {
    u8 pad_00[4];
    u8 *field_04;
} Fn8012645CInner;

typedef struct Fn8012645CState {
    u8 pad_000[0x23C];
    Fn8012645CInner *inner_23C;
} Fn8012645CState;

extern void ship_record_reset(void *arg);
extern void ship_selector_update_work_record(Fn8012645CState *state);

void ship_selector_route_callback(Fn8012645CState *state) {
    if (state->inner_23C != 0) {
        ship_record_reset(state->inner_23C->field_04 + 0x80);
        ship_selector_update_work_record(state);
    }
}
