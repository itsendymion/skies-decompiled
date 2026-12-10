extern const double lbl_8034CB78;
extern const double lbl_8034CB80;
extern const double lbl_8034CB88;
extern const double lbl_8034CB90;
extern const double lbl_8034CB98;
extern const double lbl_8034CBA0;
extern const double lbl_8034CBA8;
extern const double lbl_8034CBB0;
extern const double lbl_8034CBB8;

double fn_80260D70(double x, double y) {
    double a;
    double hz;
    double z;
    double r;
    double qx;
    int ix = (*(int *)&x) & 0x7FFFFFFF;

    if (ix < 0x3E400000) {
        if ((int)x == 0) {
            return lbl_8034CB78;
        }
    }

    z = x * x;
    r = z * (lbl_8034CB80 + z * (lbl_8034CB88 + z * (lbl_8034CB90 + z * (lbl_8034CB98 + z * (lbl_8034CBA0 + lbl_8034CBA8 * z)))));

    if (ix < 0x3FD33333) {
        return lbl_8034CB78 - (lbl_8034CBB0 * z - (z * r - x * y));
    }

    if (ix > 0x3FE90000) {
        qx = lbl_8034CBB8;
    } else {
        *(int *)&qx = ix - 0x200000;
        *((int *)&qx + 1) = 0;
    }

    hz = lbl_8034CBB0 * z - qx;
    a = lbl_8034CB78 - qx;
    return a - (hz - (z * r - x * y));
}
