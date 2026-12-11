typedef float f32;

typedef struct BattlePointXzWithin675Vector {
    f32 x;
    f32 y;
    f32 z;
} BattlePointXzWithin675Vector;

int battle_point_xz_within_67_5(BattlePointXzWithin675Vector *vector) {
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
