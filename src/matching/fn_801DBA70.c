typedef unsigned int u32;
typedef struct VaList {
    char gpr, fpr, reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];
#define va_start(arguments, format) ((void)format, __builtin_va_info(&arguments))
typedef struct Color { unsigned char r, g, b, a; } Color;
typedef struct Frame { struct Frame *previous; u32 return_address; } Frame;
extern char fatal_error_text[];
extern int fn_8025CC04(char *, const char *, void *);
extern int fn_8025CB24(char *, const char *, ...);
extern Frame *fn_8023369C(void);
extern void fn_80234444(Color foreground, Color background, const char *message);
void boot_report_fatal_error(const char *file, int line, const char *format, ...) {
    Color background = {0, 0, 255, 0};
    Color foreground = {255, 255, 255, 0};
    VaList arguments;
    int length;
    u32 count;
    Frame *frame;
    va_start(arguments, format);
    length = fn_8025CC04(fatal_error_text, format, arguments);
    length += fn_8025CB24(fatal_error_text + length, " in \"%s\" on line %d.\n", file, line);
    length += fn_8025CB24(fatal_error_text + length, "\nAddress:    Back Chain LR Save\n");
    count = 0;
    frame = fn_8023369C();
    while (frame != 0 && frame != (Frame *)-1 && count++ < 16) {
        length += fn_8025CB24(fatal_error_text + length, "0x%08X: 0x%08X 0x%08X\n",
                             frame, frame->previous, frame->return_address);
        frame = frame->previous;
    }
    fn_80234444(foreground, background, fatal_error_text);
}
