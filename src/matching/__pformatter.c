typedef unsigned long size_t;
typedef signed long long s64;
typedef unsigned short wchar_t;

typedef struct VaList {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList;

enum Justification {
    JUSTIFY_LEFT,
    JUSTIFY_RIGHT,
    JUSTIFY_ZERO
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

typedef void *(*WriteProc)(void *, const char *, size_t);

extern void *__va_arg(VaList *arguments, int type);
extern char *strchr(const char *string, int character);
extern size_t strlen(const char *string);
extern void *memchr(const void *buffer, int character, size_t count);
extern int wcstombs(
    char *output, const wchar_t *input, size_t count);
extern const char *parse_format_8025E648(
    const char *format_string, VaList *arguments, PrintFormat *format);
extern char *longlong2str_8025E14C(
    s64 value, char *buffer, PrintFormat format);
extern char *long2str_8025E428(
    long value, char *buffer, PrintFormat format);
extern char *float2str_8025D5FC(
    double value, char *buffer, PrintFormat format);
extern char *double2hex_8025DE14(
    double value, char *buffer, PrintFormat format);
extern const char lbl_802DA1E0[];
extern const wchar_t lbl_803469A0[1];

#define VA_INT(arguments) (*(int *)__va_arg((arguments), 1))
#define VA_LONG_LONG(arguments) (*(s64 *)__va_arg((arguments), 2))
#define VA_DOUBLE(arguments) (*(double *)__va_arg((arguments), 3))
#define VA_POINTER(arguments, type) \
    (*(type *)__va_arg((arguments), 1))

int __pformatter_8025CE88(
    WriteProc write_proc,
    void *write_argument,
    const char *format_string,
    VaList *arguments)
{
    int character_count;
    int characters_written;
    int field_width;
    const char *format_cursor;
    const char *conversion_start;
    PrintFormat format;
    long long_value;
    s64 long_long_value;
    double double_value;
    char buffer[512];
    char *buffer_cursor;
    char *string_end;
    char fill_character = ' ';

    format_cursor = format_string;
    characters_written = 0;

    while (*format_cursor) {
        if (!(conversion_start = strchr(format_cursor, '%'))) {
            character_count = strlen(format_cursor);
            characters_written += character_count;

            if (character_count &&
                !write_proc(
                    write_argument, format_cursor, character_count)) {
                return -1;
            }
            break;
        }

        character_count = conversion_start - format_cursor;
        characters_written += character_count;

        if (character_count &&
            !write_proc(write_argument, format_cursor, character_count)) {
            return -1;
        }

        format_cursor = conversion_start;
        format_cursor =
            parse_format_8025E648(format_cursor, arguments, &format);

        switch (format.conversion) {
        case 'd':
        case 'i':
            if (format.argument == ARGUMENT_LONG) {
                long_value = VA_INT(arguments);
            } else if (format.argument == ARGUMENT_LONG_LONG) {
                long_long_value = VA_LONG_LONG(arguments);
            } else {
                long_value = VA_INT(arguments);
            }

            if (format.argument == ARGUMENT_SHORT) {
                long_value = (short)long_value;
            }
            if (format.argument == ARGUMENT_CHAR) {
                long_value = (signed char)long_value;
            }

            if (format.argument == ARGUMENT_LONG_LONG) {
                if (!(buffer_cursor = longlong2str_8025E14C(
                          long_long_value, buffer + 512, format))) {
                    goto conversion_error;
                }
            } else {
                if (!(buffer_cursor = long2str_8025E428(
                          long_value, buffer + 512, format))) {
                    goto conversion_error;
                }
            }
            character_count = buffer + 511 - buffer_cursor;
            break;

        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (format.argument == ARGUMENT_LONG) {
                long_value = VA_INT(arguments);
            } else if (format.argument == ARGUMENT_LONG_LONG) {
                long_long_value = VA_LONG_LONG(arguments);
            } else {
                long_value = VA_INT(arguments);
            }

            if (format.argument == ARGUMENT_SHORT) {
                long_value = (unsigned short)long_value;
            }
            if (format.argument == ARGUMENT_CHAR) {
                long_value = (unsigned char)long_value;
            }

            if (format.argument == ARGUMENT_LONG_LONG) {
                if (!(buffer_cursor = longlong2str_8025E14C(
                          long_long_value, buffer + 512, format))) {
                    goto conversion_error;
                }
            } else {
                if (!(buffer_cursor = long2str_8025E428(
                          long_value, buffer + 512, format))) {
                    goto conversion_error;
                }
            }
            character_count = buffer + 511 - buffer_cursor;
            break;

        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (format.argument == ARGUMENT_LONG_DOUBLE) {
                double_value = VA_DOUBLE(arguments);
            } else {
                double_value = VA_DOUBLE(arguments);
            }

            if (!(buffer_cursor = float2str_8025D5FC(
                      double_value, buffer + 512, format))) {
                goto conversion_error;
            }
            character_count = buffer + 511 - buffer_cursor;
            break;

        case 'a':
        case 'A':
            if (format.argument == ARGUMENT_LONG_DOUBLE) {
                double_value = VA_DOUBLE(arguments);
            } else {
                double_value = VA_DOUBLE(arguments);
            }

            if (!(buffer_cursor = double2hex_8025DE14(
                      double_value, buffer + 512, format))) {
                goto conversion_error;
            }
            character_count = buffer + 511 - buffer_cursor;
            break;

        case 's':
            if (format.argument == ARGUMENT_WCHAR) {
                wchar_t *wide_string =
                    VA_POINTER(arguments, wchar_t *);

                if (!wide_string) {
                    wide_string = (wchar_t *)lbl_803469A0;
                }

                character_count =
                    wcstombs(buffer, wide_string, sizeof(buffer));
                if (character_count < 0) {
                    goto conversion_error;
                }
                buffer_cursor = buffer;
            } else {
                buffer_cursor =
                    VA_POINTER(arguments, char *);
            }

            if (!buffer_cursor) {
                buffer_cursor = (char *)lbl_802DA1E0;
            }

            if (format.alternate_form) {
                character_count = (unsigned char)*buffer_cursor++;

                if (format.precision_specified &&
                    character_count > format.precision) {
                    character_count = format.precision;
                }
            } else if (format.precision_specified) {
                character_count = format.precision;
                string_end = memchr(
                    buffer_cursor, 0, character_count);
                if (string_end) {
                    character_count = string_end - buffer_cursor;
                }
            } else {
                character_count = strlen(buffer_cursor);
            }
            break;

        case 'n':
            buffer_cursor =
                VA_POINTER(arguments, char *);

            switch (format.argument) {
            case ARGUMENT_NORMAL:
                *(int *)buffer_cursor = characters_written;
                break;
            case ARGUMENT_SHORT:
                *(short *)buffer_cursor = characters_written;
                break;
            case ARGUMENT_LONG:
                *(long *)buffer_cursor = characters_written;
                break;
            case ARGUMENT_LONG_LONG:
                *(s64 *)buffer_cursor = characters_written;
                break;
            }
            continue;

        case 'c':
            buffer_cursor = buffer;
            *buffer_cursor = VA_INT(arguments);
            character_count = 1;
            break;

        case '%':
            buffer_cursor = buffer;
            *buffer_cursor = '%';
            character_count = 1;
            break;

        case 0xFF:
        default:
conversion_error:
            character_count = strlen(conversion_start);
            characters_written += character_count;

            if (character_count &&
                !write_proc(
                    write_argument,
                    conversion_start,
                    character_count)) {
                return -1;
            }
            return characters_written;
        }

        field_width = character_count;

        if (format.justification != JUSTIFY_LEFT) {
            fill_character =
                format.justification == JUSTIFY_ZERO ? '0' : ' ';

            if ((*buffer_cursor == '+' ||
                 *buffer_cursor == '-' ||
                 *buffer_cursor == ' ') &&
                fill_character == '0') {
                if (!write_proc(
                        write_argument, buffer_cursor, 1)) {
                    return -1;
                }
                ++buffer_cursor;
                --character_count;
            }

            while (field_width < format.field_width) {
                if (!write_proc(
                        write_argument, &fill_character, 1)) {
                    return -1;
                }
                ++field_width;
            }
        }

        if (character_count &&
            !write_proc(
                write_argument, buffer_cursor, character_count)) {
            return -1;
        }

        if (format.justification == JUSTIFY_LEFT) {
            while (field_width < format.field_width) {
                char blank = ' ';

                if (!write_proc(write_argument, &blank, 1)) {
                    return -1;
                }
                ++field_width;
            }
        }

        characters_written += field_width;
    }

    return characters_written;
}
