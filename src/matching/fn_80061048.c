typedef signed char s8;

/* Terminate the string at its first '.' (strip the extension). */
void battle_string_strip_extension(s8 *str) {
    s8 c;
    s8 i = 0;

    while ((c = str[i]) != 0) {
        if (c == '.') {
            str[i] = 0;
            return;
        }
        i++;
    }
}
