typedef unsigned char u8;
typedef unsigned int u32;
typedef void *(*WriteCallback)(void *file, const void *buffer, u32 length);

extern u8 __files[];
extern void *__FileWrite(void *file, const void *buffer, u32 length);
extern int fwide(void *file, int mode);
extern int __pformatter(WriteCallback write_callback, void *file,
                        const char *format, void *arguments);

int vprintf(const char *format, void *arguments) {
    void *standard_output = __files + 0x50;

    if (fwide(standard_output, -1) >= 0) {
        return -1;
    }

    return __pformatter(__FileWrite, standard_output, format, arguments);
}
