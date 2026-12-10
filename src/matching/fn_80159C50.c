void string_centre_in_field(int width, char *destination, char *source)
{
    int length = 0;
    int scan;
    int diff;
    int padding;
    int index;
    int output;

    for (scan = 0; scan < width + 1; scan++) {
        if (source[scan] == '\0') {
            break;
        }
        length++;
    }

    diff = width - length;
    padding = diff / 2;

    for (index = 0; index < padding; index++) {
        destination[index] = ' ';
    }

    output = index;
    for (; output < width && *source != '\0'; output++, source++) {
        destination[output] = *source;
    }

    destination[output] = '\0';
}
