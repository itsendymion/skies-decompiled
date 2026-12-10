typedef signed int s32;

s32 ship_state_map_sparse(s32 value)
{
    s32 result = 1;

    if (value == 6) {
        result = 7;
    } else if (value == 7) {
        result = 8;
    } else if (value == 8) {
        result = 9;
    } else if (value == 9) {
        result = 10;
    } else if (value == 0) {
        result = 11;
    } else if (value == 1) {
        result = 12;
    } else if (value == 13) {
        result = 13;
    }

    return result;
}
