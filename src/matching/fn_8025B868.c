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

void fn_8025B868(Decimal *result, const Decimal *left, const Decimal *right)
{
    unsigned int accumulator = 0;
    unsigned char mantissa[DECIMAL_DIGIT_COUNT * 2];
    int index = left->significand.length + right->significand.length - 1;
    unsigned char *output = mantissa + index + 1;
    unsigned char *end = output;

    result->sign = 0;

    for (; index > 0; index--) {
        int right_index = right->significand.length - 1;
        int left_index = index - right_index - 1;
        int digit_count;
        int left_count;
        const unsigned char *left_digit;
        const unsigned char *right_digit;

        if (left_index < 0) {
            left_index = 0;
            right_index = index - 1;
        }

        left_digit = left->significand.digits + left_index;
        right_digit = right->significand.digits + right_index;
        digit_count = right_index + 1;
        left_count = left->significand.length - left_index;

        if (digit_count > left_count) {
            digit_count = left_count;
        }

        for (; digit_count > 0;
             digit_count--, left_digit++, right_digit--) {
            accumulator += *left_digit * *right_digit;
        }

        *--output = accumulator % 10;
        accumulator /= 10;
    }

    result->exponent = (short)(left->exponent + right->exponent);

    if (accumulator) {
        *--output = accumulator;
        result->exponent++;
    }

    for (index = 0;
         index < DECIMAL_DIGIT_COUNT && output < end;
         index++, output++) {
        result->significand.digits[index] = *output;
    }
    result->significand.length = index;

    if (output < end && *output >= 5) {
        if (*output == 5) {
            unsigned char *remaining = output + 1;

            for (; remaining < end; remaining++) {
                if (*remaining != 0) {
                    goto round;
                }
            }

            if ((output[-1] & 1) == 0) {
                return;
            }
        }
round:
        RoundDecimalUp(result, result->significand.length);
    }
}
