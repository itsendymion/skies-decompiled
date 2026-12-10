typedef signed short s16;
typedef signed int s32;

extern s32 item_category(s16 value);

s32 shop_comparison_kind(s16 value) {
    switch ((s16)item_category(value)) {
    case 0:
    case 1:
    case 2:
        return 0;
    case 5:
        return 2;
    case 6:
        return 1;
    case 3:
    case 4:
    case 7:
        return 3;
    default:
        return 4;
    }
}
