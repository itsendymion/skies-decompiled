typedef unsigned int size_t;

int fn_8025C6C4(const char *str1, const char *str2, size_t count) {
    const unsigned char *left = (const unsigned char *)str1 - 1;
    const unsigned char *right = (const unsigned char *)str2 - 1;
    count++;
    while (--count) {
        if (*++left != *++right)
            return *left < *right ? -1 : 1;
    }

    return 0;
}
