typedef float f32;

typedef struct Fn80018498Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn80018498Vector;

int battle_point_xz_within_67_5(Fn80018498Vector *vector) {
    f32 value = vector->x;
    f32 upper = 67.5f;

    if (value > upper) {
        return 0;
    }
    if (value < -67.5f) {
        return 0;
    }

    value = vector->z;
    if (value > upper) {
        return 0;
    }
    return !(value < -67.5f);
}
