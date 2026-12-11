typedef unsigned int u32;

typedef struct SpriteSelectLoadedTextureListLevel3 {
    unsigned char pad_00[0x20];
    u32 field_20;
} SpriteSelectLoadedTextureListLevel3;

typedef struct SpriteSelectLoadedTextureListLevel2 {
    unsigned char pad_00[0xC];
    SpriteSelectLoadedTextureListLevel3 *field_0C;
} SpriteSelectLoadedTextureListLevel2;

typedef struct SpriteSelectLoadedTextureListLevel1 {
    unsigned char pad_00[8];
    SpriteSelectLoadedTextureListLevel2 *field_08;
} SpriteSelectLoadedTextureListLevel1;

typedef struct SpriteSelectLoadedTextureListObject {
    SpriteSelectLoadedTextureListLevel1 *field_00;
} SpriteSelectLoadedTextureListObject;

extern void render_texture_select_list(SpriteSelectLoadedTextureListObject *object);
extern void sprite_rect_begin(int value);
extern void sprite_rect_bind_texture_and_colour(int value, int index);

int sprite_select_loaded_texture_list(SpriteSelectLoadedTextureListObject *object)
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
