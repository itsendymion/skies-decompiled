typedef float f32;

typedef struct RouteObjectClearDrawStateState {
    char pad_0[0x198];
    int field_198;
    int field_19c;
    char pad_1a0[4];
    f32 field_1a4;
} RouteObjectClearDrawStateState;

extern f32 lbl_8034BBE0;

/*
 * Clears a route object's +0x1A4 float and +0x198/+0x19C words (+0x19C
 * selects the route_object_draw_by_state handler). No-op for null.
 */
void route_object_clear_draw_state(RouteObjectClearDrawStateState *state) {
    if (state == 0) {
        return;
    }

    state->field_1a4 = lbl_8034BBE0;
    state->field_198 = 0;
    state->field_19c = 0;
}
