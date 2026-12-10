typedef float f32;

extern f32 math_signed_reciprocal_sqrt(double value);

f32 render_reciprocal_sqrt(double value) {
    return math_signed_reciprocal_sqrt(value);
}
