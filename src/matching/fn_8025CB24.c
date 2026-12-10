typedef unsigned int u32;
typedef void *(*WriteCallback)(void *context, const void *buffer, u32 length);

typedef struct VaList {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start(arguments, format) \
    ((void)format, __builtin_va_info(&arguments))

typedef struct StringControl {
    char *buffer;
    u32 capacity;
    u32 written;
} StringControl;

extern void *fn_8025CDC4(void *context, const void *buffer, u32 length);
extern int __pformatter(WriteCallback write_callback, void *context,
                        const char *format, void *arguments);

int fn_8025CB24(char *string, const char *format, ...) {
    VaList arguments;
    int end;

    va_start(arguments, format);
    {
        StringControl control;

        control.buffer = string;
        control.capacity = 0xFFFFFFFF;
        control.written = 0;
        end = __pformatter(fn_8025CDC4, &control, format, arguments);

        if (string != 0) {
            u32 terminator = 0xFFFFFFFE;

            if ((u32)end < 0xFFFFFFFF) {
                terminator = end;
            }
            string[terminator] = '\0';
        }
    }

    return end;
}
