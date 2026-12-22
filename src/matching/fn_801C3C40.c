typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct MenuDrawNumberSpritesList {
    void *sources;
    void *models;
    u32 count;
} MenuDrawNumberSpritesList;

typedef struct MenuDrawNumberSpritesDraw {
    MenuDrawNumberSpritesList *list;
    f32 z;
    f32 rgb;
    f32 alpha;
    void *resource;
    u32 color_source;
    u16 flags;
} MenuDrawNumberSpritesDraw;

typedef struct MenuDrawNumberSpritesResources {
    u8 pad_00[8];
    void *resource_08;
    u8 pad_0C[8];
    void *tables_14[5];
} MenuDrawNumberSpritesResources;

typedef struct MenuDrawNumberSpritesGlyph {
    u16 slot;
    u16 index;
} MenuDrawNumberSpritesGlyph;

extern MenuDrawNumberSpritesResources menu_resource_root;
extern const MenuDrawNumberSpritesGlyph number_sprite_glyphs[];

extern MenuDrawNumberSpritesList *sprite_file_find_group(void *resource, s32 index);
extern void menu_sprites_draw_list_at(MenuDrawNumberSpritesDraw *draw, f32 *position);

void menu_draw_number_sprites(f32 rgb, f32 *origin, u32 flags, u16 count, u32 value)
{
    MenuDrawNumberSpritesDraw draw;
    u8 digits[10];
    f32 position[2];
    u8 *digit;
    u32 step;
    u32 limit;
    u32 column;
    s32 visible;
    u32 i;
    u32 kind;
    const MenuDrawNumberSpritesGlyph *glyph;

    draw.flags = 1;
    draw.rgb = rgb;
    draw.alpha = 1.0f;
    visible = (flags & 0x8000) == 0x8000;
    draw.resource = menu_resource_root.resource_08;
    draw.z = origin[2];
    draw.color_source = 0;
    position[1] = origin[1];
    kind = flags & 3;
    if (count == 0 || count > 10) {
        return;
    }
    digits[9] = value / 1000000000;
    digits[8] = value % 1000000000 / 100000000;
    digits[7] = value % 1000000000 % 100000000 / 10000000;
    digits[6] = value % 1000000000 % 100000000 % 10000000 / 1000000;
    digits[5] = value % 1000000000 % 100000000 % 10000000 % 1000000 / 100000;
    digits[4] = value % 1000000000 % 100000000 % 10000000 % 1000000 % 100000 / 10000;
    digits[3] = value % 1000000000 % 100000000 % 10000000 % 1000000 % 100000 % 10000 / 1000;
    digits[2] = value % 1000000000 % 100000000 % 10000000 % 1000000 % 100000 % 10000 % 1000 / 100;
    digits[1] = value % 1000000000 % 100000000 % 10000000 % 1000000 % 100000 % 10000 % 1000 % 100 / 10;
    digits[0] = value % 1000000000 % 100000000 % 10000000 % 1000000 % 100000 % 10000 % 1000 % 100 % 10;
    limit = count - 1;
    digit = &digits[limit];
    step = limit * 12;
    column = kind * 11;
    for (i = 0; i < limit; i++, digit--, step -= 12) {
        if (visible == 0 && *digit != 0) {
            visible = 1;
        }
        position[0] = origin[0] - (f32)step;
        if (visible) {
            glyph = &number_sprite_glyphs[*digit + column];
            draw.list = sprite_file_find_group(menu_resource_root.tables_14[glyph->slot], glyph->index);
            menu_sprites_draw_list_at(&draw, position);
            draw.z += 0.05f;
        }
    }
    position[0] = origin[0];
    draw.list = sprite_file_find_group(menu_resource_root.tables_14[number_sprite_glyphs[digits[0] + column].slot], number_sprite_glyphs[digits[0] + column].index);
    menu_sprites_draw_list_at(&draw, position);
}
