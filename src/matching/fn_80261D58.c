extern const double lbl_802DA7B0[];
extern const double lbl_8034CC38;
extern const double lbl_8034CC40;
extern const double lbl_8034CC48;
extern const double lbl_8034CC50;
extern const double lbl_8034CC58;

extern double __fabs(double value);

double fn_80261D58(double x, double y, int iy) {
    double z;
    double r;
    double v;
    double w;
    double s;
    int ix;
    int hx;

    hx = *(int *)&x;
    ix = hx & 0x7FFFFFFF;

    if (ix < 0x3E300000) {
        if ((int)x == 0) {
            if (((ix | *((int *)&x + 1)) | (iy + 1)) == 0) {
                double absolute = __fabs(x);
                return 1.0 / absolute;
            }

            return iy == 1 ? x : lbl_8034CC40 / x;
        }
    }

    if (ix >= 0x3FE59428) {
        if (hx < 0) {
            x = -x;
            y = -y;
        }

        z = lbl_8034CC48 - x;
        w = lbl_8034CC50 - y;
        x = z + w;
        y = lbl_8034CC58;
    }

    z = x * x;
    w = z * z;
    r = lbl_802DA7B0[1] + w * (lbl_802DA7B0[3] + w * (lbl_802DA7B0[5] + w * (lbl_802DA7B0[7] + w * (lbl_802DA7B0[9] + w * lbl_802DA7B0[11]))));
    v = z * (lbl_802DA7B0[2] + w * (lbl_802DA7B0[4] + w * (lbl_802DA7B0[6] + w * (lbl_802DA7B0[8] + w * (lbl_802DA7B0[10] + w * lbl_802DA7B0[12])))));
    s = z * x;
    r = y + z * (s * (r + v) + y);
    r += lbl_802DA7B0[0] * s;
    w = x + r;

    if (ix >= 0x3FE59428) {
        v = (double)iy;
        return (1 - ((hx >> 30) & 2)) * (v - 2.0 * (x - (w * w / (w + v) - r)));
    }

    if (iy == 1) {
        return w;
    }

    {
        double a;
        double t;

        z = w;
        *((int *)&z + 1) = 0;
        v = r - (z - x);
        t = a = lbl_8034CC40 / w;
        *((int *)&t + 1) = 0;
        s = lbl_8034CC38 + t * z;
        return t + a * (s + t * v);
    }
}
