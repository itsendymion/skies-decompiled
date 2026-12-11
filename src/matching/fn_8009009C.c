typedef struct VectorSetLengthVec3 {
    float x;
    float y;
    float z;
} VectorSetLengthVec3;

extern float lbl_80348B38;
extern float math_signed_sqrt(double value);

void vector_set_length(VectorSetLengthVec3* vector, float length) {
    float scale;

    if (lbl_80348B38 == vector->x && lbl_80348B38 == vector->y &&
        lbl_80348B38 == vector->z) {
        vector->x = length;
    } else {
        scale = length / math_signed_sqrt(vector->y * vector->y +
                                     vector->x * vector->x +
                                     vector->z * vector->z);
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
    }
}
