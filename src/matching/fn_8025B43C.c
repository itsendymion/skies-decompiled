#define DECIMAL_DIGIT_COUNT 36

typedef struct Decimal {
    signed char sign;
    signed char unused;
    short exponent;
    struct {
        unsigned char length;
        unsigned char digits[DECIMAL_DIGIT_COUNT];
        unsigned char unused;
    } significand;
} Decimal;

extern const signed char lbl_802DA100[];
extern void fn_8025B77C(
    Decimal *decimal, const signed char *text, short exponent);
extern void fn_8025B868(
    Decimal *result, const Decimal *left, const Decimal *right);

void fn_8025B43C(Decimal *result, short exponent)
{
    Decimal half_power;
    Decimal saved_result;
    Decimal multiplier;
    Decimal divisor;

    switch (exponent) {
    case -64:
        fn_8025B77C(result, lbl_802DA100 + 0x25, -20);
        break;
    case -53:
        fn_8025B77C(result, lbl_802DA100 + 0x53, -16);
        break;
    case -32:
        fn_8025B77C(result, lbl_802DA100 + 0x7A, -10);
        break;
    case -16:
        fn_8025B77C(result, lbl_802DA100 + 0x92, -5);
        break;
    case -8:
        fn_8025B77C(result, lbl_802DA100 + 0x9F, -3);
        break;
    case -7:
        fn_8025B77C(result, lbl_802DA100 + 0xA6, -3);
        break;
    case -6:
        fn_8025B77C(result, lbl_802DA100 + 0xAC, -2);
        break;
    case -5:
        fn_8025B77C(result, lbl_802DA100 + 0xB2, -2);
        break;
    case -4:
        fn_8025B77C(result, lbl_802DA100 + 0xB7, -2);
        break;
    case -3:
        fn_8025B77C(result, lbl_802DA100 + 0xBB, -1);
        break;
    case -2:
        fn_8025B77C(result, lbl_802DA100 + 0xBF, -1);
        break;
    case -1:
        fn_8025B77C(result, lbl_802DA100 + 0xC2, -1);
        break;
    case 0:
        fn_8025B77C(result, lbl_802DA100 + 0xC4, 0);
        break;
    case 1:
        fn_8025B77C(result, lbl_802DA100 + 0xC6, 0);
        break;
    case 2:
        fn_8025B77C(result, lbl_802DA100 + 0xC8, 0);
        break;
    case 3:
        fn_8025B77C(result, lbl_802DA100 + 0xCA, 0);
        break;
    case 4:
        fn_8025B77C(result, lbl_802DA100 + 0xCC, 1);
        break;
    case 5:
        fn_8025B77C(result, lbl_802DA100 + 0xCF, 1);
        break;
    case 6:
        fn_8025B77C(result, lbl_802DA100 + 0xD2, 1);
        break;
    case 7:
        fn_8025B77C(result, lbl_802DA100 + 0xD5, 2);
        break;
    case 8:
        fn_8025B77C(result, lbl_802DA100 + 0xD9, 2);
        break;
    default:
        fn_8025B43C(&half_power, exponent / 2);
        fn_8025B868(result, &half_power, &half_power);
        if (exponent & 1) {
            saved_result = *result;
            if (exponent > 0) {
                fn_8025B77C(&multiplier, lbl_802DA100 + 0xC6, 0);
                fn_8025B868(result, &saved_result, &multiplier);
            } else {
                fn_8025B77C(&divisor, lbl_802DA100 + 0xC2, -1);
                fn_8025B868(result, &saved_result, &divisor);
            }
        }
        break;
    }
}
