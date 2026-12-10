typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

extern const f32 lbl_80349908;
extern const f32 lbl_8034990C;
extern const f32 lbl_80349910;
extern const f32 lbl_80349914;
extern s8 script_byte_variables[];

s32 worldmap_cell_state_at(u8 *table, s32 route, f32 x, f32 y)
{
    s32 x_index;
    s32 y_index;
    s32 offset;
    f32 delta;
    s32 value;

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

    offset = route * 0x2A0 + y_index * 0x1C;
    offset += x_index;
    value = table[offset];
    if (script_byte_variables[6] < 0x0E) {
        if (value == 7) {
            value = 0;
        }
    } else if (value == 0x0B) {
        value = 7;
    }

    return value;
}
