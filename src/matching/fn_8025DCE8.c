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

void fn_8025DCE8(Decimal *decimal, int new_length)
{
    char digit;
    char *cursor;
    int carry;

    if (new_length < 0) {
return_zero:
        decimal->exponent = 0;
        decimal->significand.length = 1;
        decimal->significand.digits[0] = '0';
        return;
    }

    if (new_length >= decimal->significand.length) {
        return;
    }

    cursor = (char *)decimal->significand.digits + new_length + 1;
    digit = *--cursor - '0';

    if (digit == 5) {
        char *remaining =
            (char *)decimal->significand.digits +
            decimal->significand.length;

        while (--remaining > cursor && *remaining == '0') {
        }
        carry = remaining == cursor ? cursor[-1] & 1 : 1;
    } else {
        carry = digit > 5;
    }

    while (new_length != 0) {
        digit = *--cursor - '0' + carry;

        if ((carry = digit > 9) != 0 || digit == 0) {
            --new_length;
        } else {
            *cursor = digit + '0';
            break;
        }
    }

    if (carry != 0) {
        decimal->exponent += 1;
        decimal->significand.length = 1;
        decimal->significand.digits[0] = '1';
        return;
    } else if (new_length == 0) {
        goto return_zero;
    }

    decimal->significand.length = new_length;
}
