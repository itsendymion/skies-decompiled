typedef struct Vec3_801C3BFC {
    float x;
    float y;
    float z;
} Vec3_801C3BFC;

extern void menu_draw_number_sprites(Vec3_801C3BFC *vector, void *object,
                        int first, int second, float value);

void menu_draw_number_sprites_at(void *object, int first, int second,
                 float x, float y, float z, float value) {
    Vec3_801C3BFC vector;

    vector.x = x;
    vector.y = y;
    vector.z = z;
    menu_draw_number_sprites(&vector, object, first, second, value);
}
