extern double fn_80262744(double value, double *integer_part);

float math_fractional_part(float value) {
    double integer_part;
    return fn_80262744(value, &integer_part);
}
