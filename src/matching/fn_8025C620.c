typedef unsigned short wchar_t;

int fn_8025C620(char *dst, wchar_t wchar) {
    int number_of_bytes;
    wchar_t wide_char;
    char *target_ptr;
    char first_byte_mark[4] = { 0x00, 0x00, 0xc0, 0xe0 };

    if (dst == 0)
        return 0;

    wide_char = wchar;
    if (wide_char < 0x0080)
        number_of_bytes = 1;
    else if (wide_char < 0x0800)
        number_of_bytes = 2;
    else
        number_of_bytes = 3;

    target_ptr = dst + number_of_bytes;

    switch (number_of_bytes) {
    case 3:
        *--target_ptr = (wide_char & 0x003f) | 0x80;
        wide_char >>= 6;
    case 2:
        *--target_ptr = (wide_char & 0x003f) | 0x80;
        wide_char >>= 6;
    case 1:
        *--target_ptr = wide_char | first_byte_mark[number_of_bytes];
    }

    return number_of_bytes;
}
