typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

extern const f32 lbl_80349908;
extern const f32 lbl_8034990C;
extern const f32 lbl_80349910;
extern const f32 lbl_80349914;
typedef struct Map {
    u8 pad_00[0x38];
    signed short mode;
    u8 pad_3A[0x47C - 0x3A];
    u8 cells[][24][28];
} Map;
extern Map *worldmap_screen_state;
extern u8 worldmap_screen_cells_open[12][14];

s32 worldmap_cell_state_masked_at(s32 route, f32 x, f32 y)
{
    s32 x_index;
    s32 y_index;
    f32 delta;
    s32 value;

    route = route <= 0 ? 0 : route - 1;
    if (x > lbl_80349910) {
        delta = x - lbl_80349908;
        x_index = (s32)(delta * lbl_8034990C);
    } else {
        x_index = 0;
    }

    if (y > lbl_80349910) {
        delta = y - lbl_80349914;
        y_index = (s32)(delta * lbl_8034990C);
    } else {
        y_index = 0;
    }

    if (x_index >= 0x1C) {
        x_index = 0x1B;
    }
    if (y_index >= 0x18) {
        y_index = 0x17;
    }

    if (worldmap_screen_cells_open[y_index / 2][x_index / 2] != 0) {
        value = worldmap_screen_state->cells[route][y_index][x_index];
        if (worldmap_screen_state->mode < 0x0E) {
            if (value == 7) {
                value = 0;
            }
        } else if (value == 0x0B) {
            value = 7;
        }
    } else {
        value = 12;
    }
    return value;
}
