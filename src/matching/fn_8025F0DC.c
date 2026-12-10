unsigned char *fn_8025F0DC(unsigned char *dst, const unsigned char *src, unsigned int n) {
    const unsigned char *src_cursor = src - 1;
    unsigned char *dst_cursor = dst - 1;
    unsigned char value;

    n++;
    while (--n != 0) {
        value = *++src_cursor;
        *++dst_cursor = value;
        if (value == '\0') {
            while (--n != 0) {
                *++dst_cursor = '\0';
            }
            return dst;
        }
    }

    return dst;
}
