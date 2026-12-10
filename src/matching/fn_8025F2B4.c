extern unsigned int fn_8025F3A4(
    int base,
    unsigned int max,
    int (*read_char)(void *, int, int),
    void *cursor,
    unsigned int *value_out,
    int *negative_out,
    int *overflow_out);
extern int fn_8025ECE4(void *cursor, int arg1, int arg2);
extern int lbl_80347C10;

int fn_8025F2B4(const char *str, const char **endptr, int base) {
    const char *cursor[2];
    unsigned int parsed;
    int negative;
    int overflow;
    unsigned int value;

    cursor[0] = str;
    cursor[1] = 0;
    value = fn_8025F3A4(
        base,
        0x7FFFFFFF,
        fn_8025ECE4,
        cursor,
        &parsed,
        &negative,
        &overflow);

    if (endptr != 0) {
        *endptr = str + parsed;
    }

    if (overflow != 0 || (negative == 0 && value > 0x7FFFFFFF) || (negative != 0 && value > 0x80000000)) {
        unsigned int result = negative != 0 ? 0x80000000 : 0x7FFFFFFF;

        lbl_80347C10 = 0x22;
        return result;
    }

    if (negative != 0) {
        return -value;
    }

    return value;
}
