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

enum ArgumentType {
    ARGUMENT_NORMAL,
    ARGUMENT_CHAR,
    ARGUMENT_SHORT,
    ARGUMENT_LONG,
    ARGUMENT_LONG_LONG,
    ARGUMENT_LONG_DOUBLE,
    ARGUMENT_WCHAR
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
extern char *long2str_8025E428(
    long value, char *buffer, PrintFormat format);
extern char *fn_8025F120(char *destination, const char *source);
extern const char lbl_802DA1E0[];

char *double2hex_8025DE14(
    double value, char *buffer, PrintFormat *format)
{
    char *cursor;
    unsigned char *bytes;
    unsigned char source_byte;
    char digit;
    double local_value;
    long exponent;
    PrintFormat exponent_format;
    int precision;
    DecimalFormat decimal_format;
    Decimal decimal;

    cursor = buffer;
    local_value = value;

    if (format->precision > 509) {
        return 0;
    }

    decimal_format.style = 0;
    decimal_format.digits = 32;
    fn_8025B05C(&decimal_format, value, &decimal);

    if (decimal.significand.digits[0] == 'I') {
        if (*(short *)&local_value & 0x8000) {
            cursor = buffer - 5;
            if (format->conversion == 'A') {
                fn_8025F120(cursor, lbl_802DA1E0 + 1);
            } else {
                fn_8025F120(cursor, lbl_802DA1E0 + 6);
            }
        } else {
            cursor = buffer - 4;
            if (format->conversion == 'A') {
                fn_8025F120(cursor, lbl_802DA1E0 + 11);
            } else {
                fn_8025F120(cursor, lbl_802DA1E0 + 15);
            }
        }

        return cursor;
    }

    if (decimal.significand.digits[0] == 'N') {
        if (*(unsigned char *)&value & 0x80) {
            cursor = buffer - 5;
            if (format->conversion == 'A') {
                fn_8025F120(cursor, lbl_802DA1E0 + 19);
            } else {
                fn_8025F120(cursor, lbl_802DA1E0 + 24);
            }
        } else {
            cursor = buffer - 4;
            if (format->conversion == 'A') {
                fn_8025F120(cursor, lbl_802DA1E0 + 29);
            } else {
                fn_8025F120(cursor, lbl_802DA1E0 + 33);
            }
        }

        return cursor;
    }

    exponent_format.justification = JUSTIFY_RIGHT;
    exponent_format.sign = SIGN_ALWAYS;
    exponent_format.precision_specified = 0;
    exponent_format.alternate_form = 0;
    exponent_format.argument = ARGUMENT_NORMAL;
    exponent_format.field_width = 0;
    exponent_format.precision = 1;
    exponent_format.conversion = 'd';

    exponent = (short)((*(short *)&local_value & 0x7FFF) >> 4) - 0x3FF;
    cursor = long2str_8025E428(exponent, buffer, exponent_format);

    if (format->conversion == 'a') {
        *--cursor = 'p';
    } else {
        *--cursor = 'P';
    }

    bytes = (unsigned char *)&value;

    for (precision = format->precision; precision >= 1; precision--) {
        source_byte = bytes[precision / 2 + 1];

        if (precision % 2) {
            digit = source_byte & 0xF;
        } else {
            digit = source_byte >> 4;
        }

        if (digit < 10) {
            digit += '0';
        } else if (format->conversion == 'a') {
            digit += 'a' - 10;
        } else {
            digit += 'A' - 10;
        }

        *--cursor = digit;
    }

    if (format->precision || format->alternate_form) {
        *--cursor = '.';
    }
    *--cursor = '1';

    if (format->conversion == 'a') {
        *--cursor = 'x';
    } else {
        *--cursor = 'X';
    }

    *--cursor = '0';

    if (*(short *)&local_value & 0x8000) {
        *--cursor = '-';
    } else if (format->sign == SIGN_ALWAYS) {
        *--cursor = '+';
    } else if (format->sign == SIGN_SPACE) {
        *--cursor = ' ';
    }

    return cursor;
}
