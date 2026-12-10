typedef unsigned char u8;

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

typedef struct DecimalFormat {
    signed char style;
    signed char unused;
    short digits;
} DecimalFormat;

enum SignMode {
    SIGN_MINUS_ONLY,
    SIGN_ALWAYS,
    SIGN_SPACE
};

typedef struct PrintFormat {
    unsigned char justification;
    unsigned char sign;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument;
    unsigned char conversion;
    int field_width;
    int precision;
} PrintFormat;

extern void fn_8025B05C(
    const DecimalFormat *format, double value, Decimal *decimal);
extern void fn_8025DCE8(Decimal *decimal, int new_length);
extern char *fn_8025F120(char *destination, const char *source);
extern const u8 lbl_802FC0A8[256];
extern const char lbl_802DA1E0[];
extern const double lbl_8034C920;

#define IS_UPPER(character) (lbl_802FC0A8[(u8)(character)] & 0x80)

char *float2str_8025D5FC(
    double value, char *buffer, PrintFormat *format)
{
    Decimal decimal;
    DecimalFormat decimal_format;
    char *cursor;
    char *digits_cursor;
    int number;
    int digits;
    int sign;
    int integer_digits;
    int fractional_digits;

    if (format->precision > 509) {
        return 0;
    }

    decimal_format.style = 0;
    decimal_format.digits = 32;
    fn_8025B05C(&decimal_format, value, &decimal);
    cursor =
        (char *)decimal.significand.digits + decimal.significand.length;

    while (decimal.significand.length > 1 && *--cursor == '0') {
        --decimal.significand.length;
        ++decimal.exponent;
    }

    switch (decimal.significand.digits[0]) {
    case '0':
        decimal.exponent = 0;
        break;

    case 'I':
        if (value < lbl_8034C920) {
            cursor = buffer - 5;

            if (IS_UPPER(format->conversion)) {
                fn_8025F120(cursor, lbl_802DA1E0 + 1);
            } else {
                fn_8025F120(cursor, lbl_802DA1E0 + 6);
            }
        } else {
            cursor = buffer - 4;

            if (IS_UPPER(format->conversion)) {
                fn_8025F120(cursor, lbl_802DA1E0 + 11);
            } else {
                fn_8025F120(cursor, lbl_802DA1E0 + 15);
            }
        }

        return cursor;

    case 'N':
        if (decimal.sign) {
            cursor = buffer - 5;

            if (IS_UPPER(format->conversion)) {
                fn_8025F120(cursor, lbl_802DA1E0 + 19);
            } else {
                fn_8025F120(cursor, lbl_802DA1E0 + 24);
            }
        } else {
            cursor = buffer - 4;

            if (IS_UPPER(format->conversion)) {
                fn_8025F120(cursor, lbl_802DA1E0 + 29);
            } else {
                fn_8025F120(cursor, lbl_802DA1E0 + 33);
            }
        }

        return cursor;
    }

    decimal.exponent += decimal.significand.length - 1;
    cursor = buffer;
    *--cursor = 0;

    switch (format->conversion) {
    case 'g':
    case 'G':
        if (decimal.significand.length > format->precision) {
            fn_8025DCE8(&decimal, format->precision);
        }

        if (decimal.exponent < -4 ||
            decimal.exponent >= format->precision) {
            if (format->alternate_form) {
                --format->precision;
            } else {
                format->precision = decimal.significand.length - 1;
            }

            if (format->conversion == 'g') {
                format->conversion = 'e';
            } else {
                format->conversion = 'E';
            }

            goto exponential_format;
        }

        if (format->alternate_form) {
            format->precision -= decimal.exponent + 1;
        } else {
            if ((format->precision =
                     decimal.significand.length -
                     (decimal.exponent + 1)) < 0) {
                format->precision = 0;
            }
        }

        goto fixed_format;

    case 'e':
    case 'E':
exponential_format:
        if (decimal.significand.length > format->precision + 1) {
            fn_8025DCE8(&decimal, format->precision + 1);
        }

        number = decimal.exponent;
        sign = '+';

        if (number < 0) {
            number = -number;
            sign = '-';
        }

        for (digits = 0; number || digits < 2; ++digits) {
            *--cursor = number % 10 + '0';
            number /= 10;
        }

        *--cursor = sign;
        *--cursor = format->conversion;

        if (buffer - cursor + format->precision > 509) {
            return 0;
        }

        if (decimal.significand.length < format->precision + 1) {
            for (number =
                     format->precision + 1 -
                     decimal.significand.length + 1;
                 --number;) {
                *--cursor = '0';
            }
        }

        for (number = decimal.significand.length,
             digits_cursor =
                 (char *)decimal.significand.digits +
                 decimal.significand.length;
             --number;) {
            *--cursor = *--digits_cursor;
        }

        if (format->precision || format->alternate_form) {
            *--cursor = '.';
        }

        *--cursor = decimal.significand.digits[0];

        if (decimal.sign) {
            *--cursor = '-';
        } else if (format->sign == SIGN_ALWAYS) {
            *--cursor = '+';
        } else if (format->sign == SIGN_SPACE) {
            *--cursor = ' ';
        }
        break;

    case 'f':
    case 'F':
fixed_format:
        fractional_digits =
            -decimal.exponent + decimal.significand.length - 1;

        if (fractional_digits < 0) {
            fractional_digits = 0;
        }

        if (fractional_digits > format->precision) {
            fn_8025DCE8(
                &decimal,
                decimal.significand.length -
                    (fractional_digits - format->precision));

            fractional_digits =
                -decimal.exponent + decimal.significand.length - 1;

            if (fractional_digits < 0) {
                fractional_digits = 0;
            }
        }

        integer_digits = decimal.exponent + 1;

        if (integer_digits < 0) {
            integer_digits = 0;
        }

        if (integer_digits + fractional_digits > 509) {
            return 0;
        }

        digits_cursor =
            (char *)decimal.significand.digits +
            decimal.significand.length;

        for (digits = 0;
             digits < format->precision - fractional_digits;
             ++digits) {
            *--cursor = '0';
        }

        for (digits = 0;
             digits < fractional_digits &&
             digits < decimal.significand.length;
             ++digits) {
            *--cursor = *--digits_cursor;
        }

        for (; digits < fractional_digits; ++digits) {
            *--cursor = '0';
        }

        if (format->precision || format->alternate_form) {
            *--cursor = '.';
        }

        if (integer_digits) {
            for (digits = 0;
                 digits < integer_digits -
                     decimal.significand.length;
                 ++digits) {
                *--cursor = '0';
            }

            for (; digits < integer_digits; ++digits) {
                *--cursor = *--digits_cursor;
            }
        } else {
            *--cursor = '0';
        }

        if (decimal.sign) {
            *--cursor = '-';
        } else if (format->sign == SIGN_ALWAYS) {
            *--cursor = '+';
        } else if (format->sign == SIGN_SPACE) {
            *--cursor = ' ';
        }
        break;
    }

    return cursor;
}
