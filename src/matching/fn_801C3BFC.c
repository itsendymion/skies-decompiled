typedef struct MenuDrawNumberSpritesAtVec3 {
    float x;
    float y;
    float z;
} MenuDrawNumberSpritesAtVec3;

extern void menu_draw_number_sprites(MenuDrawNumberSpritesAtVec3 *vector, void *object,
                        int first, int second, float value);

void menu_draw_number_sprites_at(void *object, int first, int second,
                 float x, float y, float z, float value) {
    MenuDrawNumberSpritesAtVec3 vector;

    vector.x = x;
    vector.y = y;
    vector.z = z;
    menu_draw_number_sprites(&vector, object, first, second, value);
}
