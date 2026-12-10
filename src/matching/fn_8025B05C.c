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

typedef struct DecimalFormat {
    signed char style;
    signed char unused;
    short digits;
} DecimalFormat;

extern void fn_8025B200(Decimal *decimal, double value);

static inline int DecimalRoundDirection(const Decimal *decimal, int digits)
{
    const unsigned char *digit = decimal->significand.digits + digits;

    if (*digit > 5) {
        return 1;
    }
    if (*digit < 5) {
        return -1;
    }

    {
        const unsigned char *end =
            decimal->significand.digits + decimal->significand.length;

        for (digit++; digit < end; digit++) {
            if (*digit != 0) {
                return 1;
            }
        }
    }

    if (decimal->significand.digits[digits - 1] & 1) {
        return 1;
    }

    return -1;
}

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

static inline void RoundDecimal(Decimal *decimal, int digits)
{
    if (digits > 0 && digits < decimal->significand.length) {
        int direction = DecimalRoundDirection(decimal, digits);
        decimal->significand.length = digits;

        if (direction >= 0) {
            RoundDecimalUp(decimal, digits);
        }
    }
}

void fn_8025B05C(const DecimalFormat *format, double value, Decimal *decimal)
{
    short digits = format->digits;
    int index;

    fn_8025B200(decimal, value);

    if (decimal->significand.digits[0] > 9) {
        return;
    }

    if (digits > DECIMAL_DIGIT_COUNT) {
        digits = DECIMAL_DIGIT_COUNT;
    }

    RoundDecimal(decimal, digits);

    while (decimal->significand.length < digits) {
        decimal->significand.digits[decimal->significand.length++] = 0;
    }

    decimal->exponent -= decimal->significand.length - 1;

    for (index = 0; index < decimal->significand.length; index++) {
        decimal->significand.digits[index] += '0';
    }
}
