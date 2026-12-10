extern const double lbl_8034CC00;
extern const double lbl_8034CC08;
extern const double lbl_8034CC10;
extern const double lbl_8034CC18;
extern const double lbl_8034CC20;
extern const double lbl_8034CC28;
extern const double lbl_8034CC30;

double fn_80261CB8(double x, double y, int iy) {
    double z;
    double r;
    double v;
    int ix = (*(int *)&x) & 0x7FFFFFFF;

    if (ix < 0x3E400000) {
        if ((int)x == 0) {
            return x;
        }
    }

    z = x * x;
    v = z * x;
    r = lbl_8034CC00 + z * (lbl_8034CC08 + z * (lbl_8034CC10 + z * (lbl_8034CC18 + lbl_8034CC20 * z)));

    if (iy == 0) {
        return x + v * (lbl_8034CC28 + z * r);
    }

    return x - ((z * (lbl_8034CC30 * y - v * r) - y) - lbl_8034CC28 * v);
}
