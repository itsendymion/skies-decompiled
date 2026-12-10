int fn_80253318(char *str) {
    int length;

    length = 0;
    if (str == 0) {
        return 0;
    }

    while (*str != 0) {
        str++;
        length++;
    }

    return length;
}
