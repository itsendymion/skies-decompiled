void string_to_lower(char *str) {
    char c;

    if (str == 0) {
        return;
    }

    while ((c = *str) != 0) {
        if (c >= 'A' && c <= 'Z') {
            *str = *str + 0x20;
        }
        str++;
    }
}
