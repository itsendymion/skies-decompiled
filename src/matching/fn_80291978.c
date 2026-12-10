typedef float f32;

extern double __frsqrte(double value);

#pragma fp_contract on
f32 math_signed_reciprocal_sqrt(double value) {
    f32 input;

    if (value < 0.0) {
        value = -value;
        input = value;
        if (input > 0.0f) {
            double estimate = __frsqrte(input);

            estimate = (0.5 * estimate) * (3.0 - (input * (estimate * estimate)));
            estimate = (0.5 * estimate) * (3.0 - (input * (estimate * estimate)));
            estimate = (0.5 * estimate) * (3.0 - (input * (estimate * estimate)));
            {
                volatile f32 output = input * estimate;
                input = output;
            }
        }
        input = -input;
    } else {
        input = value;
        if (input > 0.0f) {
            double estimate = __frsqrte(input);

            estimate = (0.5 * estimate) * (3.0 - (input * (estimate * estimate)));
            estimate = (0.5 * estimate) * (3.0 - (input * (estimate * estimate)));
            estimate = (0.5 * estimate) * (3.0 - (input * (estimate * estimate)));
            {
                volatile f32 output = input * estimate;
                input = output;
            }
        }
    }

    return 1.0f / input;
}
#pragma fp_contract reset
