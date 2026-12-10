extern const double lbl_8034CCC8;
extern const double lbl_8034CCD0;
extern const double lbl_8034CCD8;
extern const double lbl_8034CCE0;
extern const double lbl_8034CCE8;

extern double fn_802622B0(double magnitude, double sign);

static inline int classify_double(double value) {
    switch ((*(int *)&value) & 0x7FF00000) {
    case 0x7FF00000:
        if (((*(int *)&value) & 0xFFFFF) || (*((int *)&value + 1) & 0xFFFFFFFF)) {
            return 1;
        }

        return 2;
    case 0:
        if (((*(int *)&value) & 0xFFFFF) || (*((int *)&value + 1) & 0xFFFFFFFF)) {
            return 5;
        }

        return 3;
    }

    return 4;
}

double fn_80262580(double value, int scale) {
    int exponent;
    int high;
    int low;

    if (!(classify_double(value) > 2) || lbl_8034CCC8 == value) {
        return value;
    }

    high = *(int *)&value;
    low = *((int *)&value + 1);
    exponent = (high & 0x7FF00000) >> 20;

    if (exponent == 0) {
        if ((low | (high & 0x7FFFFFFF)) == 0) {
            return value;
        }

        value *= lbl_8034CCD0;
        high = *(int *)&value;
        exponent = ((high & 0x7FF00000) >> 20) - 54;

        if (scale < -50000) {
            return lbl_8034CCD8 * value;
        }
    }

    if (exponent == 0x7FF) {
        return value + value;
    }

    exponent += scale;

    if (exponent > 0x7FE) {
        return lbl_8034CCE0 * fn_802622B0(lbl_8034CCE0, value);
    }

    if (exponent > 0) {
        *(int *)&value = (high & 0x800FFFFF) | (exponent << 20);
        return value;
    }

    if (exponent <= -54) {
        if (scale > 50000) {
            return lbl_8034CCE0 * fn_802622B0(lbl_8034CCE0, value);
        }

        return lbl_8034CCD8 * fn_802622B0(lbl_8034CCD8, value);
    }

    exponent += 54;
    *(int *)&value = (high & 0x800FFFFF) | (exponent << 20);
    return lbl_8034CCE8 * value;
}
