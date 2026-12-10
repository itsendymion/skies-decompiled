#define DOUBLE_MANTISSA_BITS 53

typedef struct Decimal {
    signed char sign;
    signed char unused;
    short exponent;
    struct {
        unsigned char length;
        unsigned char digits[36];
        unsigned char unused;
    } significand;
} Decimal;

#define HIGH_WORD(value) (*(int *)&(value))
#define LOW_WORD(value) (*(1 + (int *)&(value)))

extern int fn_8025BC04(unsigned int value);
extern void fn_8025B43C(Decimal *decimal, short exponent);
extern void fn_8025BAF4(Decimal *decimal, unsigned long long value);
extern void fn_8025B868(
    Decimal *result, const Decimal *left, const Decimal *right);
extern double fn_802624F4(double value, int *exponent);
extern double fn_80262580(double value, int exponent);
extern double fn_80262744(double value, double *integer);
extern unsigned long long fn_8025A7B4(double value);

extern const double lbl_8034C910;

static inline int ClassifyDouble(double value)
{
    switch (HIGH_WORD(value) & 0x7FF00000) {
    case 0x7FF00000:
        if ((HIGH_WORD(value) & 0x000FFFFF) ||
            (LOW_WORD(value) & 0xFFFFFFFF)) {
            return 1;
        }
        return 2;
    case 0:
        if ((HIGH_WORD(value) & 0x000FFFFF) ||
            (LOW_WORD(value) & 0xFFFFFFFF)) {
            return 5;
        }
        return 3;
    }
    return 4;
}

static inline int CountTrailingZero(double value)
{
    if (LOW_WORD(value) != 0U) {
        return fn_8025BC04(LOW_WORD(value));
    }
    return 32 + fn_8025BC04(HIGH_WORD(value) | 0x100000);
}

void fn_8025B200(Decimal *decimal, double value)
{
    signed char sign = ((HIGH_WORD(value) & 0x80000000) != 0);

    if (lbl_8034C910 == value) {
        decimal->sign = sign;
        decimal->exponent = 0;
        decimal->significand.length = 1;
        decimal->significand.digits[0] = 0;
        return;
    }

    if (!(ClassifyDouble(value) > 2)) {
        decimal->sign = sign;
        decimal->exponent = 0;
        decimal->significand.length = 1;
        decimal->significand.digits[0] =
            (ClassifyDouble(value) == 1) ? 'N' : 'I';
        return;
    }

    if (sign != 0) {
        value = -value;
    }

    {
        int exponent;
        double fraction = fn_802624F4(value, &exponent);
        short extracted_bits =
            DOUBLE_MANTISSA_BITS - CountTrailingZero(fraction);
        Decimal integer_decimal;
        Decimal power_decimal;
        double integer;

        fn_8025B43C(&power_decimal, exponent - extracted_bits);
        fn_80262744(
            fn_80262580(fraction, extracted_bits), &integer);
        fn_8025BAF4(&integer_decimal, fn_8025A7B4(integer));
        fn_8025B868(decimal, &integer_decimal, &power_decimal);
        decimal->sign = sign;
    }
}
