typedef unsigned char u8;
typedef int s32;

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
    u8 justification;
    u8 sign;
    u8 precision_specified;
    u8 alternate_form;
    u8 argument;
    u8 conversion;
    s32 field_width;
    s32 precision;
} PrintFormat;

extern const u8 lbl_802FC0A8[256];
extern void *__va_arg(VaList *arguments, int type);

#define IS_DIGIT(c) (lbl_802FC0A8[(u8)(c)] & 0x10)
#define VA_INT(arguments) (*(int *)__va_arg((arguments), 1))

const char *parse_format_8025E648(
    const char *format_string,
    VaList *arguments,
    PrintFormat *format)
{
    PrintFormat parsed;
    const char *cursor = format_string;
    int character;
    int flag_found;

    parsed.justification = JUSTIFY_RIGHT;
    parsed.sign = SIGN_MINUS_ONLY;
    parsed.precision_specified = 0;
    parsed.alternate_form = 0;
    parsed.argument = ARGUMENT_NORMAL;
    parsed.field_width = 0;
    parsed.precision = 0;

    if ((character = *++cursor) == '%') {
        parsed.conversion = character;
        *format = parsed;
        return cursor + 1;
    }

    for (;;) {
        flag_found = 1;

        switch (character) {
        case '-':
            parsed.justification = JUSTIFY_LEFT;
            break;
        case '+':
            parsed.sign = SIGN_ALWAYS;
            break;
        case ' ':
            if (parsed.sign != SIGN_ALWAYS) {
                parsed.sign = SIGN_SPACE;
            }
            break;
        case '#':
            parsed.alternate_form = 1;
            break;
        case '0':
            if (parsed.justification != JUSTIFY_LEFT) {
                parsed.justification = JUSTIFY_ZERO;
            }
            break;
        default:
            flag_found = 0;
            break;
        }

        if (flag_found) {
            character = *++cursor;
        } else {
            break;
        }
    }

    if (character == '*') {
        if ((parsed.field_width = VA_INT(arguments)) < 0) {
            parsed.justification = JUSTIFY_LEFT;
            parsed.field_width = -parsed.field_width;
        }
        character = *++cursor;
    } else {
        while (IS_DIGIT(character)) {
            parsed.field_width =
                (parsed.field_width * 10) + (character - '0');
            character = *++cursor;
        }
    }

    if (parsed.field_width > 509) {
        parsed.conversion = 0xFF;
        *format = parsed;
        return cursor + 1;
    }

    if (character == '.') {
        parsed.precision_specified = 1;

        if ((character = *++cursor) == '*') {
            if ((parsed.precision = VA_INT(arguments)) < 0) {
                parsed.precision_specified = 0;
            }
            character = *++cursor;
        } else {
            while (IS_DIGIT(character)) {
                parsed.precision =
                    (parsed.precision * 10) + (character - '0');
                character = *++cursor;
            }
        }
    }

    flag_found = 1;

    switch (character) {
    case 'h':
        parsed.argument = ARGUMENT_SHORT;
        if (cursor[1] == 'h') {
            parsed.argument = ARGUMENT_CHAR;
            character = *++cursor;
        }
        break;
    case 'l':
        parsed.argument = ARGUMENT_LONG;
        if (cursor[1] == 'l') {
            parsed.argument = ARGUMENT_LONG_LONG;
            character = *++cursor;
        }
        break;
    case 'L':
        parsed.argument = ARGUMENT_LONG_DOUBLE;
        break;
    default:
        flag_found = 0;
        break;
    }

    if (flag_found) {
        character = *++cursor;
    }

    parsed.conversion = character;

    switch (character) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (parsed.argument == ARGUMENT_LONG_DOUBLE) {
            parsed.conversion = 0xFF;
            break;
        }
        if (!parsed.precision_specified) {
            parsed.precision = 1;
        } else if (parsed.justification == JUSTIFY_ZERO) {
            parsed.justification = JUSTIFY_RIGHT;
        }
        break;

    case 'f':
    case 'F':
        if (parsed.argument == ARGUMENT_SHORT ||
            parsed.argument == ARGUMENT_LONG_LONG) {
            parsed.conversion = 0xFF;
            break;
        }
        if (!parsed.precision_specified) {
            parsed.precision = 6;
        }
        break;

    case 'a':
    case 'A':
        if (!parsed.precision_specified) {
            parsed.precision = 13;
        }
        if (parsed.argument == ARGUMENT_SHORT ||
            parsed.argument == ARGUMENT_LONG_LONG ||
            parsed.argument == ARGUMENT_CHAR) {
            parsed.conversion = 0xFF;
        }
        break;

    case 'g':
    case 'G':
        if (!parsed.precision) {
            parsed.precision = 1;
        }
    case 'e':
    case 'E':
        if (parsed.argument == ARGUMENT_SHORT ||
            parsed.argument == ARGUMENT_LONG_LONG ||
            parsed.argument == ARGUMENT_CHAR) {
            parsed.conversion = 0xFF;
            break;
        }
        if (!parsed.precision_specified) {
            parsed.precision = 6;
        }
        break;

    case 'p':
        parsed.conversion = 'x';
        parsed.alternate_form = 1;
        parsed.argument = ARGUMENT_LONG;
        parsed.precision = 8;
        break;

    case 'c':
        if (parsed.argument == ARGUMENT_LONG) {
            parsed.argument = ARGUMENT_WCHAR;
        } else if (parsed.precision_specified ||
                   parsed.argument != ARGUMENT_NORMAL) {
            parsed.conversion = 0xFF;
        }
        break;

    case 's':
        if (parsed.argument == ARGUMENT_LONG) {
            parsed.argument = ARGUMENT_WCHAR;
        } else if (parsed.argument != ARGUMENT_NORMAL) {
            parsed.conversion = 0xFF;
        }
        break;

    case 'n':
        if (parsed.argument == ARGUMENT_LONG_DOUBLE) {
            parsed.conversion = 0xFF;
        }
        break;

    default:
        parsed.conversion = 0xFF;
        break;
    }

    *format = parsed;
    return cursor + 1;
}
