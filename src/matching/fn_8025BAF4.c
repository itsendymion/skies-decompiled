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

void fn_8025BAF4(Decimal *decimal, unsigned long long value)
{
    decimal->sign = 0;

    if (value == 0) {
        decimal->exponent = 0;
        decimal->significand.length = 1;
        decimal->significand.digits[0] = 0;
        return;
    }

    decimal->significand.length = 0;

    for (; value != 0; value /= 10) {
        decimal->significand.digits[decimal->significand.length++] =
            value % 10;
    }

    {
        unsigned char *first = decimal->significand.digits;
        unsigned char *last =
            decimal->significand.digits + decimal->significand.length;

        for (; first < --last; ++first) {
            unsigned char digit = *first;
            *first = *last;
            *last = digit;
        }
    }

    decimal->exponent = decimal->significand.length - 1;
}
