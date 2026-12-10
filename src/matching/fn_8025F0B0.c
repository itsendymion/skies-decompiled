unsigned char *fn_8025F0B0(unsigned char *dst, const unsigned char *src) {
    const unsigned char *src_cursor = src - 1;
    unsigned char *dst_cursor = dst - 1;
    unsigned char value;

    do {
        value = *++dst_cursor;
    } while (value != '\0');

    dst_cursor--;
    do {
        value = *++src_cursor;
        *++dst_cursor = value;
    } while (value != '\0');

    return dst;
}
