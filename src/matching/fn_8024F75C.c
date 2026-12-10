extern double __frsqrte(double value);

static inline float vector_sqrt(float value) {
    static const double half = 0.5;
    static const double three = 3.0;
    volatile float result;

    if (value > 0.0f) {
        double estimate = __frsqrte((double)value);
        estimate = half * estimate * (three - estimate * estimate * value);
        estimate = half * estimate * (three - estimate * estimate * value);
        estimate = half * estimate * (three - estimate * estimate * value);
        result = (float)(value * estimate);
        return result;
    }
    return value;
}

void fn_8024F75C(float *dst, float x, float y, float z) {
    float dx = -x;
    float dy = -y;
    float dz = 1.0f - z;
    float length = vector_sqrt(dx * dx + dy * dy + dz * dz);
    float inv_length = 1.0f / length;

    dst[13] = dx * inv_length;
    dst[14] = dy * inv_length;
    dst[15] = dz * inv_length;
    dst[10] = -1000000000000000000.0f * x;
    dst[11] = -1000000000000000000.0f * y;
    dst[12] = -1000000000000000000.0f * z;
}
