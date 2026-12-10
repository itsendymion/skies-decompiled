typedef unsigned long size_t;
typedef unsigned short wchar_t;

extern int fn_8025C620(char *destination, wchar_t character);
extern char *fn_8025F0DC(char *destination, const char *source, size_t count);

inline int wctomb(char *destination, wchar_t character) {
    return fn_8025C620(destination, character);
}

size_t wcstombs(char *pSrc, const wchar_t *pwcs, size_t n) {
    int chars_written = 0;
    int result;
    char temp[3];
    wchar_t *source;

    if (!pSrc || !pwcs) {
        return 0;
    }

    source = (wchar_t *)pwcs;

    while (chars_written <= n) {
        if (!*source) {
            *(pSrc + chars_written) = '\0';
            break;
        } else {
            result = wctomb(temp, *source++);

            if ((chars_written + result) <= n) {
                fn_8025F0DC(pSrc + chars_written, temp, result);
                chars_written += result;
            } else {
                break;
            }
        }
    }

    return chars_written;
}
