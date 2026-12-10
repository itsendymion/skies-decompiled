typedef unsigned char u8;
typedef unsigned int u32;

void fn_80257B30(void *dest, int val, u32 count) {
    u32 v = (u8)val;
    u32 i;
    union {
        u8 *cpd;
        u32 *lpd;
    } dstu;

    dstu.cpd = (u8 *)dest - 1;

    if (count >= 32) {
        i = ~(u32)dstu.cpd & 3;

        if (i) {
            count -= i;

            do {
                *++dstu.cpd = (u8)v;
            } while (--i);
        }

        if (v) {
            v |= ((v << 24) | (v << 16) | (v << 8));
        }

        dstu.lpd = (((u32 *)(dstu.cpd + 1)) - 1);
        i = (count >> 5);

        if (i) {
            do {
                *++dstu.lpd = v;
                *++dstu.lpd = v;
                *++dstu.lpd = v;
                *++dstu.lpd = v;
                *++dstu.lpd = v;
                *++dstu.lpd = v;
                *++dstu.lpd = v;
                *++dstu.lpd = v;
            } while (--i);
        }

        i = ((count & 31) >> 2);

        if (i) {
            do {
                *++dstu.lpd = v;
            } while (--i);
        }

        dstu.cpd = (((u8 *)(dstu.lpd + 1)) - 1);
        count &= 3;
    }

    if (count) {
        do {
            *++dstu.cpd = (u8)v;
        } while (--count);
    }
}
