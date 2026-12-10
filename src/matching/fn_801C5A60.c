typedef float f32;

typedef struct Fn801C5A60Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn801C5A60Vector;

extern void render_matrix_transform_point(void *object, Fn801C5A60Vector *value,
                        void *context);

void matrix_transform_point_checked(void *object, const Fn801C5A60Vector *value, void *context) {
    Fn801C5A60Vector copy;

    if (object != 0 && value != 0 && context != 0) {
        copy.x = value->x;
        copy.y = value->y;
        copy.z = value->z;
        render_matrix_transform_point(object, &copy, context);
    }
}
