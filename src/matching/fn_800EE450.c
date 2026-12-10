typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct ControllerState {
    char pad_00[8];
    u32 flags_08;
    char pad_0C[8];
    s16 stick_x_14;
    s16 stick_y_16;
} ControllerState;

typedef struct CameraState {
    char pad_00[0x0C];
    s32 offset_x_0C;
    s32 offset_y_10;
} CameraState;

extern ControllerState *pad_record_table[];
extern CameraState *worldmap_screen_state;

s32 worldmap_cursor_move_by_stick(void) {
    if ((pad_record_table[0]->flags_08 & 0x00001000) != 0 ||
        (pad_record_table[0]->flags_08 & 0x00000200) != 0 ||
        (pad_record_table[0]->flags_08 & 0x00000800) != 0) {
        return 0;
    }

    worldmap_screen_state->offset_x_0C += pad_record_table[0]->stick_x_14 / 0x10;
    worldmap_screen_state->offset_y_10 += pad_record_table[0]->stick_y_16 / 0x10;

    if (worldmap_screen_state->offset_y_10 < 0x34) {
        worldmap_screen_state->offset_y_10 = 0x34;
    } else if (worldmap_screen_state->offset_y_10 > 0x1B4) {
        worldmap_screen_state->offset_y_10 = 0x1B4;
    }

    if (worldmap_screen_state->offset_x_0C < 0x24) {
        worldmap_screen_state->offset_x_0C = 0x24;
    } else if (worldmap_screen_state->offset_x_0C > 0x1E4) {
        worldmap_screen_state->offset_x_0C = 0x1E4;
    }

    return -1;
}
