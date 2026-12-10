extern const double lbl_8034CCB0;
extern const double lbl_8034CCB8;

double fn_802623AC(double value) {
    int high;
    int low;
    int exponent;
    unsigned int mask;
    unsigned int rounded;

    high = *(int *)&value;
    low = *((int *)&value + 1);
    exponent = ((high >> 20) & 0x7FF) - 0x3FF;

    if (exponent < 20) {
        if (exponent < 0) {
            if (lbl_8034CCB0 + value > lbl_8034CCB8) {
                if (high >= 0) {
                    low = 0;
                    high = 0;
                } else if (((high & 0x7FFFFFFF) | low) != 0) {
                    high = 0xBFF00000;
                    low = 0;
                }
            }
        } else {
            mask = 0xFFFFF >> exponent;

            if (((high & mask) | low) == 0) {
                return value;
            }

            if (lbl_8034CCB0 + value > lbl_8034CCB8) {
                if (high < 0) {
                    high += 0x100000 >> exponent;
                }

                high &= ~mask;
                low = 0;
            }
        }
    } else if (exponent > 51) {
        if (exponent == 0x400) {
            return value + value;
        }

        return value;
    } else {
        mask = 0xFFFFFFFF >> (exponent - 20);

        if ((low & mask) == 0) {
            return value;
        }

        if (lbl_8034CCB0 + value > lbl_8034CCB8) {
            if (high < 0) {
                if (exponent == 20) {
                    high += 1;
                } else {
                    rounded = low + (1 << (52 - exponent));

                    if (rounded < (unsigned int)low) {
                        high += 1;
                    }

                    low = rounded;
                }
            }

            low &= ~mask;
        }
    }

    *(int *)&value = high;
    *((int *)&value + 1) = low;
    return value;
}
