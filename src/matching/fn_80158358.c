typedef struct {
    char pad_0[0x8];
    int field_8;
    int field_c;
    int field_10;
    char pad_14[0x28];
    int field_3c;
    int field_40;
    int field_44;
} ShipDisplayControlConfigureEmitterState;

/*
 * Stores an emitter state's configuration fields (see ship_effect_slot_bind).
 */
void ship_display_control_configure_emitter(
    ShipDisplayControlConfigureEmitterState *state,
    int field_10,
    int field_8,
    int field_3c,
    int field_40,
    int field_c,
    int field_44
) {
    state->field_10 = field_10;
    state->field_8 = field_8;
    state->field_c = field_c;
    state->field_3c = field_3c;
    state->field_40 = field_40;
    state->field_44 = field_44;
}
