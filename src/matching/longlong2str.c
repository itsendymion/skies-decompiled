typedef signed long long s64;

enum Justification {
    JUSTIFY_LEFT,
    JUSTIFY_RIGHT,
    JUSTIFY_ZERO
};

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

char *longlong2str_8025E14C(s64 value, char *buffer, PrintFormat *format)
{
    unsigned long long unsigned_value;
    unsigned long long base;
    char *cursor;
    int digit;
    int digits;
    int negative;

    unsigned_value = value;
    negative = 0;
    cursor = buffer;
    *--cursor = '\0';
    digits = 0;

    if (value == 0 && format->precision == 0 &&
        !(format->alternate_form && format->conversion == 'o')) {
        return cursor;
    }

    switch (format->conversion) {
    case 'd':
    case 'i':
        base = 10;
        if (value < 0) {
            unsigned_value = -unsigned_value;
            negative = 1;
        }
        break;
    case 'o':
        base = 8;
        format->sign = SIGN_MINUS_ONLY;
        break;
    case 'u':
        base = 10;
        format->sign = SIGN_MINUS_ONLY;
        break;
    case 'x':
    case 'X':
        base = 16;
        format->sign = SIGN_MINUS_ONLY;
        break;
    }

    do {
        digit = unsigned_value % base;
        unsigned_value /= base;

        if (digit < 10) {
            digit += '0';
        } else {
            digit -= 10;
            if (format->conversion == 'x') {
                digit += 'a';
            } else {
                digit += 'A';
            }
        }

        *--cursor = digit;
        ++digits;
    } while (unsigned_value != 0);

    if (base == 8 && format->alternate_form && *cursor != '0') {
        *--cursor = '0';
        ++digits;
    }

    if (format->justification == JUSTIFY_ZERO) {
        format->precision = format->field_width;

        if (negative || format->sign != SIGN_MINUS_ONLY) {
            --format->precision;
        }

        if (base == 16 && format->alternate_form) {
            format->precision -= 2;
        }
    }

    if (buffer - cursor + format->precision > 509) {
        return 0;
    }

    while (digits < format->precision) {
        *--cursor = '0';
        ++digits;
    }

    if (base == 16 && format->alternate_form) {
        *--cursor = format->conversion;
        *--cursor = '0';
    }

    if (negative) {
        *--cursor = '-';
    } else if (format->sign == SIGN_ALWAYS) {
        *--cursor = '+';
    } else if (format->sign == SIGN_SPACE) {
        *--cursor = ' ';
    }

    return cursor;
}
