extern const double lbl_8034CCF8;

extern int fn_802609D0(double x, double y[2]);
extern double fn_80261D58(double x, double y, int iy);

double fn_80262918(double x) {
    double y[2];
    int n;
    int ix;

    ix = *(int *)&x;
    ix &= 0x7FFFFFFF;

    if (ix <= 0x3FE921FB) {
        return fn_80261D58(x, lbl_8034CCF8, 1);
    } else if (ix >= 0x7FF00000) {
        return x - x;
    } else {
        n = fn_802609D0(x, y);
        return fn_80261D58(y[0], y[1], 1 - ((n & 1) << 1));
    }
}
