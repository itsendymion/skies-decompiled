typedef unsigned char u8;
typedef unsigned int u32;

u8 *fn_8025ED74(u8 *str, const u8 *substr) {
    u8 *scan = str - 1;
    u32 current;
    u32 first;

    if (substr == 0) {
        return str;
    }

    first = *substr;
    if (first != 0) {
        goto load_next;
    }

    return str;

compare:
    if (current == first) {
        u32 lhs_ch;
        u32 rhs_ch;
        u8 *lhs = scan - 1;
        const u8 *rhs = substr - 1;

        do {
            lhs_ch = *++lhs;
            rhs_ch = *++rhs;
            if (lhs_ch != rhs_ch) {
                break;
            }
        } while (lhs_ch != 0);

        if (rhs_ch == 0) {
            return scan;
        }
    }

load_next:
    current = *++scan;
    if (current != 0) {
        goto compare;
    }

    return 0;
}
