double fn_802622B0(double magnitude, double sign) {
    *(int *)&magnitude = (*(int *)&magnitude & 0x7FFFFFFF) | (*(int *)&sign & 0x80000000);
    return magnitude;
}
