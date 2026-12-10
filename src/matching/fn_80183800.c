typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

extern u8 game_progress[];
extern int item_use_stat_value(int selector, int index);

int item_use_stat_below_cap(int selector, int index)
{
    int value = item_use_stat_value(
        selector, *(s8 *)(game_progress + index + 0x328));

    switch (selector) {
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
        return (s16)value < 999;
    case 59:
        return (s16)value < 9999;
    case 60:
        return (s16)value < 99;
    default:
        return 0;
    }
}
