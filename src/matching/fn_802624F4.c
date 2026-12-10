extern const double lbl_8034CCC0;

double fn_802624F4(double value, int *exponent) {
    int high;
    int absolute_high;
    int low;

    high = *(int *)&value;
    absolute_high = high & 0x7FFFFFFF;
    low = *((int *)&value + 1);
    *exponent = 0;

    if (absolute_high >= 0x7FF00000 || ((absolute_high | low) == 0)) {
        return value;
    }

    if (absolute_high < 0x100000) {
        value *= lbl_8034CCC0;
        high = *(int *)&value;
        absolute_high = high & 0x7FFFFFFF;
        *exponent = -54;
    }

    *exponent += (absolute_high >> 20) - 1022;
    high = (high & 0x800FFFFF) | 0x3FE00000;
    *(int *)&value = high;
    return value;
}
