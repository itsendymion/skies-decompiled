typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ShipSelectorRecordSettleState {
    u8 pad_00[0x24];
    u32 flags_24;
    u8 pad_28[0x10];
    float transform_38[3];
    u32 value_44;
    u32 value_48;
    u32 value_4C;
    int ready_50;
    u8 pad_54[0x0C];
    u32 value_60;
    u32 value_64;
    u32 value_68;
} ShipSelectorRecordSettleState;

extern void ship_path_sample_forward(float *output, int mode, float angle);
extern int ship_positions_within_10_then_sample(void *unused, float first_angle, float second_angle);

void ship_selector_record_settle(ShipSelectorRecordSettleState *state,
                 ShipSelectorRecordSettleState *nested,
                 u32 mask) {
    ship_path_sample_forward(state->transform_38, 1, 0.0f);

    if (ship_positions_within_10_then_sample(state, 10.0f, 12.0f)) {
        nested->value_44 = state->value_44;
        nested->value_48 = state->value_48;
        nested->value_4C = state->value_4C;
        nested->flags_24 &= ~mask;
        nested->flags_24 |= 0x20;
    } else if (nested->ready_50 != 0) {
        if (mask & 0x80) {
            u32 value = nested->value_60;
            state->value_44 = value;
            nested->value_44 = value;
        }
        if (mask & 0x100) {
            u32 value = nested->value_64;
            state->value_48 = value;
            nested->value_48 = value;
        }
        if (mask & 0x200) {
            u32 value = nested->value_68;
            state->value_4C = value;
            nested->value_4C = value;
        }
        nested->flags_24 &= ~(1u << 5);
        nested->flags_24 |= mask;
    }
}
