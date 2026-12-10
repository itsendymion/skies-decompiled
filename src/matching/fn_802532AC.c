typedef signed char s8;
typedef unsigned char u8;

void fn_802532AC(u8 *dst, u8 *src) {
    do {
        *dst = *src;
        dst++;
    } while ((s8)*++src != 0);
}
