typedef signed short s16;
typedef int s32;

s32 item_category(s16 value)
{
    s32 category;

    if (value < 0x50) {
        category = 0;
    } else if (value < 0xA0) {
        category = 1;
    } else if (value < 0xF0) {
        category = 2;
    } else if (value < 0x140) {
        category = 3;
    } else if (value < 0x190) {
        category = 4;
    } else if (value < 0x1B8) {
        category = 5;
    } else if (value < 0x1E0) {
        category = 6;
    } else {
        category = 7;
    }

    return category;
}
