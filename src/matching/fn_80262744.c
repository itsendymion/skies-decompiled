double fn_80262744(double value, double *integer_part) {
    int high;
    int low;
    int exponent;
    unsigned int mask;

    high = *(int *)&value;
    low = *((int *)&value + 1);
    exponent = ((high >> 20) & 0x7FF) - 0x3FF;

    if (exponent < 20) {
        if (exponent < 0) {
            *(int *)integer_part = high & 0x80000000;
            *((int *)integer_part + 1) = 0;
            return value;
        }

        mask = 0xFFFFF >> exponent;

        if (((high & mask) | low) == 0) {
            *integer_part = value;
            *(int *)&value = high & 0x80000000;
            *((int *)&value + 1) = 0;
            return value;
        }

        *(int *)integer_part = high & ~mask;
        *((int *)integer_part + 1) = 0;
        return value - *integer_part;
    }

    if (exponent > 51) {
        *integer_part = value;
        *(int *)&value = high & 0x80000000;
        *((int *)&value + 1) = 0;
        return value;
    }

    mask = 0xFFFFFFFF >> (exponent - 20);

    if ((low & mask) == 0) {
        *integer_part = value;
        *(int *)&value = high & 0x80000000;
        *((int *)&value + 1) = 0;
        return value;
    }

    *(int *)integer_part = high;
    *((int *)integer_part + 1) = low & ~mask;
    return value - *integer_part;
}
