typedef struct MusyxVector {
    float x;
    float y;
    float z;
} MusyxVector;

extern double __frsqrte(double value);
extern const float lbl_8034CE60;
extern const double lbl_8034CE68;
extern const double lbl_8034CE70;

static inline float vector_sqrt(float value)
{
    volatile float result;

    if (value > lbl_8034CE60) {
        double estimate = __frsqrte((double)value);
        estimate = lbl_8034CE68 * estimate *
                   (lbl_8034CE70 -
                    estimate * estimate * value);
        estimate = lbl_8034CE68 * estimate *
                   (lbl_8034CE70 -
                    estimate * estimate * value);
        estimate = lbl_8034CE68 * estimate *
                   (lbl_8034CE70 -
                    estimate * estimate * value);
        result = (float)(value * estimate);
        return result;
    }
    return value;
}

float fn_80281544(MusyxVector *vector)
{
    float length =
        vector_sqrt(vector->x * vector->x +
                    vector->y * vector->y +
                    vector->z * vector->z);

    vector->x /= length;
    vector->y /= length;
    vector->z /= length;
    return length;
}
