typedef unsigned char u8;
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

extern u8 __files[];
extern void *__FileWrite(void *file, const void *buffer, u32 length);
extern int fwide(void *file, int mode);
extern int __pformatter(WriteCallback write_callback, void *context,
                        const char *format, void *arguments);

int fn_8025CCF8(const char *format, ...) {
    int result;
    VaList arguments;
    void *standard_output = __files + 0x50;

    if (fwide(standard_output, -1) >= 0) {
        return -1;
    }

    va_start(arguments, format);
    result = __pformatter(__FileWrite, standard_output, format, arguments);
    return result;
}
