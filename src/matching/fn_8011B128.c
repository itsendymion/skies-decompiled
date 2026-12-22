typedef struct VaList {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start(arguments, format) \
    ((void)format, __builtin_va_info(&arguments))

extern int fn_8025CC04(char *string, const char *format, void *arguments);
extern char *fn_8025EDDC(char *string, const char *delimiters);
extern char *strchr(const char *string, int character);
__declspec(section ".sdata") extern const char debug_line_separators[];

int debug_format_lines(int arg0, const char *format, ...)
{
    char buffer[256];
    VaList arguments;
    int result;

    if (format != 0 && format[0] != '\0') {
        va_start(arguments, format);
        result = fn_8025CC04(buffer, format, arguments);
        {
            char *line;
            char *carriage_return;

            line = fn_8025EDDC(buffer, debug_line_separators);
            carriage_return = strchr(line, '\r');
            if (carriage_return != 0) {
                *carriage_return = '\0';
            }

            goto scan_next_line;
        scan_line:
            carriage_return = strchr(line, '\r');
            if (carriage_return != 0) {
                *carriage_return = '\0';
            }
        scan_next_line:
            line = fn_8025EDDC(0, debug_line_separators);
            if (line != 0) {
                goto scan_line;
            }
        }

        return result;
    }

    return 0;
}
