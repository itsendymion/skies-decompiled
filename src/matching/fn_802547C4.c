typedef signed char s8;

extern int fn_80257138(void);
extern void fn_8025712C(int value);
extern void OSReport(const char *format);

int fn_802547C4(char *message) {
    int result = 0;
    int saved;
    s8 value;
    s8 text[2];

    while (result == 0 && (value = *message++) != 0) {
        saved = fn_80257138();
        text[0] = value;
        text[1] = 0;
        fn_8025712C(0);
        OSReport((char *)text);
        fn_8025712C(saved);
        result = 0;
    }
    return result;
}
