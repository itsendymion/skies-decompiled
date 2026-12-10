typedef unsigned char u8;

enum ScanState {
    SCAN_START = 0x01,
    SCAN_CHECK_FOR_ZERO = 0x02,
    SCAN_LEADING_ZERO = 0x04,
    SCAN_NEED_DIGIT = 0x08,
    SCAN_DIGIT_LOOP = 0x10,
    SCAN_FINISHED = 0x20,
    SCAN_FAILURE = 0x40
};

extern const u8 lbl_802FC0A8[256];
extern const u8 upper_case_table[256];

#define IS_SPACE(c) (lbl_802FC0A8[(u8)(c)] & 0x06)
#define IS_DIGIT(c) (lbl_802FC0A8[(u8)(c)] & 0x10)
#define IS_ALPHA(c) (lbl_802FC0A8[(u8)(c)] & 0xC0)
#define TO_UPPER(c) ((c) == -1 ? -1 : upper_case_table[(u8)(c)])
#define FINAL_STATE(state) ((state) & (SCAN_FINISHED | SCAN_FAILURE))
#define SUCCESS(state) ((state) & (SCAN_LEADING_ZERO | SCAN_DIGIT_LOOP | SCAN_FINISHED))
#define FETCH() (count++, read_proc(read_arg, 0, 0))
#define UNFETCH(c) read_proc(read_arg, (c), 1)

unsigned long fn_8025F3A4(
    int base,
    int max_width,
    int (*read_proc)(void *, int, int),
    void *read_arg,
    int *chars_scanned,
    int *negative,
    int *overflow) {
    int scan_state = SCAN_START;
    int count = 0;
    int spaces = 0;
    unsigned long value = 0;
    unsigned long value_max = 0;
    int c;

    *negative = *overflow = 0;

    if (base < 0 || base == 1 || base > 36 || max_width < 1) {
        scan_state = SCAN_FAILURE;
    } else {
        c = FETCH();
    }

    if (base != 0) {
        value_max = 0xFFFFFFFF / base;
    }

    while (count <= max_width && c != -1 && !FINAL_STATE(scan_state)) {
        switch (scan_state) {
        case SCAN_START:
            if (IS_SPACE(c)) {
                c = FETCH();
                count--;
                spaces++;
                break;
            }

            if (c == '+') {
                c = FETCH();
            } else if (c == '-') {
                c = FETCH();
                *negative = 1;
            }

            scan_state = SCAN_CHECK_FOR_ZERO;
            break;

        case SCAN_CHECK_FOR_ZERO:
            if (base == 0 || base == 16) {
                if (c == '0') {
                    scan_state = SCAN_LEADING_ZERO;
                    c = FETCH();
                    break;
                }
            }

            scan_state = SCAN_NEED_DIGIT;
            break;

        case SCAN_LEADING_ZERO:
            if (c == 'X' || c == 'x') {
                base = 16;
                scan_state = SCAN_NEED_DIGIT;
                c = FETCH();
                break;
            }

            if (base == 0) {
                base = 8;
            }

            scan_state = SCAN_DIGIT_LOOP;
            break;

        case SCAN_NEED_DIGIT:
        case SCAN_DIGIT_LOOP:
            if (base == 0) {
                base = 10;
            }

            if (value_max == 0) {
                value_max = 0xFFFFFFFF / base;
            }

            if (IS_DIGIT(c)) {
                if ((c -= '0') >= base) {
                    if (scan_state == SCAN_DIGIT_LOOP) {
                        scan_state = SCAN_FINISHED;
                    } else {
                        scan_state = SCAN_FAILURE;
                    }

                    c += '0';
                    break;
                }
            } else if (!IS_ALPHA(c) || (TO_UPPER(c) - 'A' + 10) >= base) {
                if (scan_state == SCAN_DIGIT_LOOP) {
                    scan_state = SCAN_FINISHED;
                } else {
                    scan_state = SCAN_FAILURE;
                }

                break;
            } else {
                c = TO_UPPER(c) - 'A' + 10;
            }

            if (value > value_max) {
                *overflow = 1;
            }

            value *= base;

            if (c > (0xFFFFFFFF - value)) {
                *overflow = 1;
            }

            value += c;
            scan_state = SCAN_DIGIT_LOOP;
            c = FETCH();
            break;
        }
    }

    if (!SUCCESS(scan_state)) {
        count = 0;
        value = 0;
        *chars_scanned = 0;
    } else {
        count--;
        *chars_scanned = count + spaces;
    }

    UNFETCH(c);
    return value;
}
