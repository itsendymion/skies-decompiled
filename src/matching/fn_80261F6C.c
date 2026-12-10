extern const double lbl_802DA818[];
extern const double lbl_8034CC70;
extern const double lbl_8034CC78;

extern double __fabs(double value);

double fn_80261F6C(double x) {
    const double *table = lbl_802DA818;
    double w;
    double s1;
    double s2;
    double z;
    int ix;
    int hx;
    int id;

    hx = *(int *)&x;
    ix = hx & 0x7FFFFFFF;

    if (ix >= 0x44100000) {
        if (ix > 0x7FF00000 || (ix == 0x7FF00000 && *((int *)&x + 1) != 0)) {
            return x + x;
        }

        if (hx > 0) {
            return table[3] + table[7];
        }

        return -table[3] - table[7];
    }

    if (ix < 0x3FDC0000) {
        if (ix < 0x3E200000) {
            if (lbl_8034CC70 + x > lbl_8034CC78) {
                return x;
            }
        }

        id = -1;
    } else {
        x = __fabs(x);

        if (ix < 0x3FF30000) {
            if (ix < 0x3FE60000) {
                id = 0;
                x = (2.0 * x - lbl_8034CC78) / (2.0 + x);
            } else {
                id = 1;
                x = (x - lbl_8034CC78) / (lbl_8034CC78 + x);
            }
        } else if (ix < 0x40038000) {
            id = 2;
            x = (x - 1.5) / (lbl_8034CC78 + 1.5 * x);
        } else {
            id = 3;
            x = -1.0 / x;
        }
    }

    z = x * x;
    w = z * z;
    s1 = z * (table[8] + w * (table[10] + w * (table[12] + w * (table[14] + w * (table[16] + w * table[18])))));
    s2 = w * (table[9] + w * (table[11] + w * (table[13] + w * (table[15] + w * table[17]))));

    if (id < 0) {
        return x - x * (s1 + s2);
    }

    {
        const double *entry = table + id;
        z = entry[0] - ((x * (s1 + s2) - entry[4]) - x);
    }
    return hx < 0 ? -z : z;
}
