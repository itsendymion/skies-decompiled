typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn801278F0Child {
    u8 pad_00[0x24];
    s32 field_24;
} Fn801278F0Child;

typedef struct Fn801278F0State {
    u8 pad_00[0x08];
    Fn801278F0Child *child_08;
    u8 pad_0C[0x30];
    s16 count_3C;
    s16 count_3E;
    u8 pad_40[0x2A4];
    s32 first_2E4;
    u8 pad_2E8[0x08];
    s32 second_2F0;
} Fn801278F0State;

typedef struct Fn801278F0Output {
    u8 pad_00[0x10];
    s8 code_10;
    u8 value_11;
    u8 pad_12[0x04];
    u8 active_16;
} Fn801278F0Output;

typedef struct Fn801278F0Global {
    u8 pad_00[0x4C];
    int field_4C;
} Fn801278F0Global;

extern Fn801278F0Global *ship_route_entry;

void ship_selector_raise_hit_cues(Fn801278F0State *state, Fn801278F0Output *output) {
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
