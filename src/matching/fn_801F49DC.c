typedef signed short s16;
typedef signed int s32;

extern s32 item_category(s16 value);

s16 item_category_first_id(s16 value)
{
    s16 result;

    switch (item_category(value)) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 0x50;
        break;
    case 2:
        result = 0xA0;
        break;
    case 3:
        result = 0xF0;
        break;
    case 4:
        result = 0x140;
        break;
    case 5:
        result = 0x190;
        break;
    case 6:
        result = 0x1B8;
        break;
    case 7:
        result = 0x1E0;
        break;
    default:
        result = 0;
        break;
    }

    return result;
}
