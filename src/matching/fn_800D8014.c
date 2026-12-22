typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipMenuResetForModePair {
    f32 first;
    f32 second;
} ShipMenuResetForModePair;

typedef struct ShipMenuResetForModeState {
    s16 remaining_00;
    s16 mode_02;
    s32 selected_04;
    f32 level_08;
    s16 enabled_0C[3];
    char pad_12[0x02];
    ShipMenuResetForModePair pairs_14[6];
} ShipMenuResetForModeState;

typedef struct ShipMenuResetForModeInputRow {
    char pad_00[0x02];
    s8 field_02;
    s8 field_03;
    char pad_04[8];
} ShipMenuResetForModeInputRow;

extern s8 script_byte_variables[];
extern ShipMenuResetForModeInputRow pad_button_hold_frames[];
extern s32 active_pad_index;
extern char ship_menu_reset_for_mode_message1[];
extern char ship_menu_reset_for_mode_message2[];
extern const f32 lbl_80349534;
extern const f32 lbl_80349544;
extern const f32 lbl_80349554;
extern const f32 lbl_80349558;
extern const f32 lbl_80349560;

extern s32 field_ship_has_bridge_script(void);
extern void debug_print_compiled_out(const char *format, ...);

void ship_menu_reset_for_mode(ShipMenuResetForModeState *state)
{
    s8 mode = script_byte_variables[0x11];
    s32 i;
    s32 found;

    switch (mode) {
    case 0:
        if (field_ship_has_bridge_script() == 0) {
            debug_print_compiled_out(ship_menu_reset_for_mode_message1, script_byte_variables[6], mode);
        }
        state->enabled_0C[0] = state->enabled_0C[1] = state->enabled_0C[2] = 1;
        state->mode_02 = 3;
        break;
    case 1:
        state->enabled_0C[0] = 1;
        state->enabled_0C[1] = 0;
        state->enabled_0C[2] = 1;
        state->mode_02 = 2;
        break;
    case 2:
        if (field_ship_has_bridge_script() == 0) {
            debug_print_compiled_out(ship_menu_reset_for_mode_message1, script_byte_variables[6], mode);
        }
        state->enabled_0C[0] = 0;
        state->enabled_0C[1] = 1;
        state->enabled_0C[2] = 0;
        state->mode_02 = 1;
        break;
    default:
        debug_print_compiled_out(ship_menu_reset_for_mode_message2, mode);
        break;
    }

    state->remaining_00 = found = i = 0;
    state->selected_04 = found;
    do {
        if (found == 0 && state->enabled_0C[i] != 0) {
            state->pairs_14[i].first = lbl_80349544;
            found++;
            state->pairs_14[i].second = lbl_80349558;
            state->pairs_14[i + 3].first = lbl_80349534;
            state->pairs_14[i + 3].second = lbl_80349554;
        } else {
            state->pairs_14[i].first = state->pairs_14[i].second = state->pairs_14[i + 3].first = state->pairs_14[i + 3].second = lbl_80349560;
        }
        i++;
    } while (i < 3);

    pad_button_hold_frames[active_pad_index].field_03 = 0;
    pad_button_hold_frames[active_pad_index].field_02 = 0;
    state->level_08 = lbl_80349560;
}
