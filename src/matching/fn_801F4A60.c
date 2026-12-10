typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern s32 item_category(s16 value);

s8 item_category_list_length(s16 value)
{
    s8 result;

    switch (item_category(value)) {
    case 0:
        result = 0x50;
        break;
    case 1:
        result = 0x50;
        break;
    case 2:
        result = 0x50;
        break;
    case 3:
        result = 0x50;
        break;
    case 4:
        result = 0x50;
        break;
    case 5:
        result = 0x28;
        break;
    case 6:
        result = 0x28;
        break;
    case 7:
        result = 0x1E;
        break;
    default:
        result = 0;
        break;
    }

    return result;
}
