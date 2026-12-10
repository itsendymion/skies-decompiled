typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern void vector_normalise(Vec3 *vec);

/* Normalises a vector in place (zero vectors are left unchanged). */
void battle_vector_normalise(Vec3 *arg0) {
    Vec3 sp8;

    sp8.x = arg0->x;
    sp8.y = arg0->y;
    sp8.z = arg0->z;
    vector_normalise(&sp8);
    arg0->x = sp8.x;
    arg0->y = sp8.y;
    arg0->z = sp8.z;
}
