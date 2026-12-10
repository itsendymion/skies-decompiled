typedef unsigned int u32;

typedef struct Fn801D80A0Level3 {
    unsigned char pad_00[0x20];
    u32 field_20;
} Fn801D80A0Level3;

typedef struct Fn801D80A0Level2 {
    unsigned char pad_00[0xC];
    Fn801D80A0Level3 *field_0C;
} Fn801D80A0Level2;

typedef struct Fn801D80A0Level1 {
    unsigned char pad_00[8];
    Fn801D80A0Level2 *field_08;
} Fn801D80A0Level1;

typedef struct Fn801D80A0Object {
    Fn801D80A0Level1 *field_00;
} Fn801D80A0Object;

extern void render_texture_select_list(Fn801D80A0Object *object);
extern void sprite_rect_begin(int value);
extern void sprite_rect_bind_texture_and_colour(int value, int index);

int sprite_select_loaded_texture_list(Fn801D80A0Object *object)
{
    int result = 0;

    if (object != 0 && object->field_00 != 0 &&
        object->field_00->field_08 != 0 &&
        object->field_00->field_08->field_0C != 0 &&
        object->field_00->field_08->field_0C->field_20 != 0) {
        render_texture_select_list(object);
        sprite_rect_begin(1);
        sprite_rect_bind_texture_and_colour(0, -1);
        result = 1;
    }
    return result;
}
