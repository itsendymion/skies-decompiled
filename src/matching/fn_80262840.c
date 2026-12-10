extern const double lbl_8034CCF0;

extern double fn_80260D70(double x, double y);
extern int fn_802609D0(double x, double y[2]);
extern double fn_80261CB8(double x, double y, int iy);

double fn_80262840(double x) {
    double y[2];
    int n;
    int ix;

    ix = *(int *)&x;
    ix &= 0x7FFFFFFF;

    if (ix <= 0x3FE921FB) {
        return fn_80261CB8(x, lbl_8034CCF0, 0);
    } else if (ix >= 0x7FF00000) {
        return x - x;
    } else {
        n = fn_802609D0(x, y);

        switch (n & 3) {
        case 0:
            return fn_80261CB8(y[0], y[1], 1);
        case 1:
            return fn_80260D70(y[0], y[1]);
        case 2:
            return -fn_80261CB8(y[0], y[1], 1);
        default:
            return -fn_80260D70(y[0], y[1]);
        }
    }
}
