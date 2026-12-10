typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

/* Parses a save-command name: returns its kind (-1 → 0xFF for unknown) and
 * writes the numeric value encoded after the command letter. */
u8 battle_parse_save_command_name(s8 *name, s32 *output)
{
    s8 digits[] = "0123456789";
    s8 letters[] = "abgABG";
    s32 factor = 1000000;
    s32 value = 0;
    s32 kind = -1;
    s16 i, j;

    switch (name[0]) {
    case 'P':
    case 'p':
        kind = 3;
        break;
    case 'C':
    case 'c':
        return 0;
    case 'M':
    case 'm':
        for (j = 0; j < 3; ++j) {
            if (name[1] == letters[j] || name[1] == letters[j + 3]) {
                value += j * 1000;
                break;
            }
        }
        {
            s16 i;
            s32 factor = 100;

            for (i = 2; i < 5; ++i) {
                for (j = 0; j < 10; ++j) {
                    if (digits[j] == name[i]) {
                        value += factor * j;
                        break;
                    }
                }
                factor /= 10;
            }
        }
        value += 10000000;
        kind = 0;
        break;
    case 'E':
    case 'e':
        for (i = 1; i < 8; ++i) {
            for (j = 0; j < 10; ++j) {
                if (digits[j] == name[i]) {
                    value += factor * j;
                    break;
                }
            }
            factor /= 10;
        }
        kind = 1;
        break;
    case 'F':
    case 'f':
        kind = 2;
        break;
    case 'D':
    case 'd':
        if (name[1] == '0') {
            kind = 2;
        }
        break;
    }
    *output = value;
    return kind;
}
