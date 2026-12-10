typedef struct VaList {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start(arguments, format) \
    ((void)format, __builtin_va_info(&arguments))

extern int vprintf(const char *format, void *arguments);

void OSReport(char *message, ...)
{
    VaList arguments;

    va_start(arguments, message);
    vprintf(message, arguments);
}
