char *strchr(const char *string, int character) {
    const unsigned char *cursor = (const unsigned char *)string - 1;
    unsigned char value = (unsigned char)character;
    unsigned char current;

    while ((current = *++cursor) != '\0') {
        if (current == value) {
            return (char *)cursor;
        }
    }

    if (value == '\0') {
        return (char *)cursor;
    }

    return 0;
}
