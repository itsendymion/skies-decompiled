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

static inline void RoundDecimalUp(Decimal *decimal, int digits)
{
    unsigned char *first = decimal->significand.digits;
    unsigned char *digit = first + digits - 1;

    while (1) {
        if (*digit < 9) {
            *digit += 1;
            break;
        }
        if (digit == first) {
            *digit = 1;
            decimal->exponent++;
            break;
        }
        *digit-- = 0;
    }
}

void fn_8025B77C(Decimal *decimal, const signed char *text, short exponent)
{
    int digit_count;

    decimal->exponent = exponent;
    decimal->sign = 0;

    for (digit_count = 0;
         digit_count < DECIMAL_DIGIT_COUNT && *text != '\0';) {
        decimal->significand.digits[digit_count++] = *text++ - '0';
    }
    decimal->significand.length = digit_count;

    if (*text != '\0' && *text >= 5) {
        const signed char *remaining = text + 1;

        for (; *remaining != '\0'; remaining++) {
            if (*remaining != '0') {
                goto round;
            }
        }

        if ((decimal->significand.digits[digit_count - 1] & 1) == 0) {
            return;
        }
round:
        RoundDecimalUp(decimal, decimal->significand.length);
    }
}
