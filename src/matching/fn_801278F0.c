typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct ShipSelectorRaiseHitCuesChild {
    u8 pad_00[0x24];
    s32 field_24;
} ShipSelectorRaiseHitCuesChild;

typedef struct ShipSelectorRaiseHitCuesState {
    u8 pad_00[0x08];
    ShipSelectorRaiseHitCuesChild *child_08;
    u8 pad_0C[0x30];
    s16 count_3C;
    s16 count_3E;
    u8 pad_40[0x2A4];
    s32 first_2E4;
    u8 pad_2E8[0x08];
    s32 second_2F0;
} ShipSelectorRaiseHitCuesState;

typedef struct ShipSelectorRaiseHitCuesOutput {
    u8 pad_00[0x10];
    s8 code_10;
    u8 value_11;
    u8 pad_12[0x04];
    u8 active_16;
} ShipSelectorRaiseHitCuesOutput;

typedef struct ShipSelectorRaiseHitCuesGlobal {
    u8 pad_00[0x4C];
    int field_4C;
} ShipSelectorRaiseHitCuesGlobal;

extern ShipSelectorRaiseHitCuesGlobal *ship_route_entry;

void ship_selector_raise_hit_cues(ShipSelectorRaiseHitCuesState *state, ShipSelectorRaiseHitCuesOutput *output) {
    if (state->first_2E4 != 0) {
        state->count_3C++;
        if (ship_route_entry->field_4C == 0) {
            s32 value = state->child_08->field_24;

            output->code_10 = -127;
            output->value_11 = 0;
            if (value != 0) {
                output->active_16 = 1;
            }
        }
    }

    if (state->second_2F0 != 0) {
        state->count_3E++;
        if (ship_route_entry->field_4C == 0) {
            s32 value = state->child_08->field_24;

            output->code_10 = -126;
            output->value_11 = 0;
            if (value != 0) {
                output->active_16 = 1;
            }
        }
    }
}
