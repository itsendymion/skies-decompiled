typedef unsigned char u8;

extern char *lbl_803469B0;
extern char *lbl_803469B4;

char *fn_8025EDDC(char *string, const char *delimiters) {
    u8 vector[32] = {0};
    u8 *scan;
    int ch;

    if (string != 0) {
        lbl_803469B4 = string;
    }

    scan = (u8 *)delimiters - 1;
    while ((ch = *++scan) != 0) {
        vector[(ch >> 3) & 31] |= 1 << (ch & 7);
    }

    scan = (u8 *)lbl_803469B4 - 1;
    while ((ch = *++scan) != 0) {
        if ((vector[(ch >> 3) & 31] & (1 << (ch & 7))) == 0) {
            break;
        }
    }

    if (ch == 0) {
        lbl_803469B4 = lbl_803469B0;
        return 0;
    }

    string = (char *)scan;
    while ((ch = *++scan) != 0) {
        if ((vector[(ch >> 3) & 31] & (1 << (ch & 7))) != 0) {
            break;
        }
    }

    if (ch == 0) {
        lbl_803469B4 = lbl_803469B0;
    } else {
        lbl_803469B4 = (char *)scan + 1;
        *scan = 0;
    }

    return string;
}
