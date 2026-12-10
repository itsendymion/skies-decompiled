extern double fn_80261F6C(double);
extern double __fabs(double);

static const double tiny = 1.0e-300;
static const double zero = 0.0;
static const double pi_o_4 = 7.8539816339744827900E-01;
static const double pi_o_2 = 1.5707963267948965580E+00;
static const double pi = 3.1415926535897931160E+00;
static const double pi_lo = 1.2246467991473531772E-16;

#define HIGH_WORD(value) (*(int *)&(value))
#define LOW_WORD(value) (*((unsigned *)&(value) + 1))

double fn_8025FB78(double y, double x)
{
    double z;
    int k;
    int m;
    int hx;
    int hy;
    int ix;
    int iy;
    unsigned lx;
    unsigned ly;

    hx = HIGH_WORD(x);
    ix = hx & 0x7fffffff;
    lx = LOW_WORD(x);
    hy = HIGH_WORD(y);
    iy = hy & 0x7fffffff;
    ly = LOW_WORD(y);
    if (((ix | ((lx | -lx) >> 31)) > 0x7ff00000)
        || ((iy | ((ly | -ly) >> 31)) > 0x7ff00000)) {
        return x + y;
    }
    if ((hx - 0x3ff00000 | lx) == 0) {
        return fn_80261F6C(y);
    }
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);

    if ((iy | ly) == 0) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return pi + tiny;
        case 3:
            return -pi - tiny;
        }
    }
    if ((ix | lx) == 0) {
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;
    }

    if (ix == 0x7ff00000) {
        if (iy == 0x7ff00000) {
            switch (m) {
            case 0:
                return pi_o_4 + tiny;
            case 1:
                return -pi_o_4 - tiny;
            case 2:
                return 3.0 * pi_o_4 + tiny;
            case 3:
                return -3.0 * pi_o_4 - tiny;
            }
        } else {
            switch (m) {
            case 0:
                return zero;
            case 1:
                return -zero;
            case 2:
                return pi + tiny;
            case 3:
                return -pi - tiny;
            }
        }
    }
    if (iy == 0x7ff00000) {
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;
    }

    k = (iy - ix) >> 20;
    if (k > 60) {
        z = pi_o_2 + 0.5 * pi_lo;
    } else if (hx < 0 && k < -60) {
        z = 0.0;
    } else {
        z = fn_80261F6C(__fabs(y / x));
    }
    switch (m) {
    case 0:
        return z;
    case 1:
        HIGH_WORD(z) ^= 0x80000000;
        return z;
    case 2:
        return pi - (z - pi_lo);
    default:
        return (z - pi_lo) - pi;
    }
}
