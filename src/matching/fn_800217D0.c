typedef signed int s32;
typedef unsigned int u32;

s32 battle_selector_result_code(u32 type, u32 *flags)
{
    s32 result;

    result = -1;
    switch (type) {
    case 0:
    case 2:
        result = 2;
        break;
    case 1:
    case 3:
        result = 7;
        break;
    case 4:
        result = 6;
        break;
    case 5:
        result = 4;
        break;
    case 6:
        result = 8;
        break;
    case 7:
        result = 5;
        break;
    case 8:
        result = 12;
        break;
    case 9:
        result = 17;
        break;
    case 10:
        result = 20;
        break;
    case 11:
        result = 29;
        break;
    case 15:
        result = 19;
        break;
    case 12:
        result = 24;
        break;
    case 13:
        result = 25;
        break;
    case 17:
        *flags = *flags | 0x00100000;
        result = 4;
        break;
    case 14:
        result = 14;
        break;
    case 19:
        result = 15;
        break;
    case 22:
        break;
    }

    while (((signed short)result) < 0) {
    }

    return result;
}
