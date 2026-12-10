double fn_802623AC(float value);

float math_round_toward_zero(float value) {
    float out;

    if (value < 0.0f) {
        double abs_value = __fabs(value);
        float result = fn_802623AC((float)abs_value);

        out = -result;
    } else {
        double abs_value = __fabs(value);
        float result = fn_802623AC((float)abs_value);

        out = result;
    }

    return out;
}
