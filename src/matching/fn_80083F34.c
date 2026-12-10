typedef signed char s8;
typedef signed int s32;
typedef float f32;

extern f32 lbl_80348AC8;
extern f32 lbl_80348AD8;

f32 battle_board_cell_coordinate(s32 value, s32 mode)
{
    f32 result;

    switch ((s8)mode) {
    case 1:
        result = (f32)((s8)value * 15 - 75);
        break;
    case 2:
        result = (f32)((s8)value * 15 - 75);
        result += lbl_80348AD8;
        break;
    case 3:
        result = (f32)((s8)value * 15 - 75);
        result += lbl_80348AC8;
        break;
    }

    return result;
}
