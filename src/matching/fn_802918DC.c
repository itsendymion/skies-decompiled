double fn_8026216C(double value);

float math_round_away_from_zero(float value) {
    float out;

    if (value < 0.0f) {
        double abs_value = __fabs(value);
        float result = fn_8026216C((float)abs_value);

        out = -result;
    } else {
        double abs_value = __fabs(value);
        float result = fn_8026216C((float)abs_value);

        out = result;
    }

    return out;
}
