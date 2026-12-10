unsigned long strlen(const char *str) {
    const unsigned char *cursor = (const unsigned char *)str - 1;
    unsigned long length = -1;

    do {
        length++;
    } while (*++cursor != '\0');

    return length;
}
