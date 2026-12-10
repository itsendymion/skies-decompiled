typedef unsigned int u32;
typedef void *(*WriteCallback)(void *context, const void *buffer, u32 length);

typedef struct StringControl {
    char *buffer;
    u32 capacity;
    u32 written;
} StringControl;

extern void *fn_8025CDC4(void *context, const void *buffer, u32 length);
extern int __pformatter(WriteCallback write_callback, void *context,
                        const char *format, void *arguments);

int fn_8025CC04(char *string, const char *format, void *arguments) {
    int end;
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

    return end;
}
