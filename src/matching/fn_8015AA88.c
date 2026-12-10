typedef signed int s32;
typedef unsigned int u32;

s32 ship_id_1e4_to_index(u32 identifier)
{
    s32 result = -1;

    if (identifier == 0x1E4) {
        result = 0x17;
    } else if (identifier == 0x1E5) {
        result = 0x1A;
    } else if (identifier == 0x1E6) {
        result = 2;
    } else if (identifier == 0x1E7) {
        result = 0x20;
    } else if (identifier == 0x1E8) {
        result = 4;
    } else if (identifier == 0x1E9) {
        result = 0x14;
    }

    return result;
}
