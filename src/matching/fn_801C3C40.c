typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801C3C40List {
    void *sources;
    void *models;
    u32 count;
} Fn801C3C40List;

typedef struct Fn801C3C40Draw {
    Fn801C3C40List *list;
    f32 z;
    f32 rgb;
    f32 alpha;
    void *resource;
    u32 color_source;
    u16 flags;
} Fn801C3C40Draw;

typedef struct Fn801C3C40Resources {
    u8 pad_00[8];
    void *resource_08;
    u8 pad_0C[8];
    void *tables_14[5];
} Fn801C3C40Resources;

typedef struct Fn801C3C40Glyph {
    u16 slot;
    u16 index;
} Fn801C3C40Glyph;

extern Fn801C3C40Resources lbl_803082D0;
extern const Fn801C3C40Glyph lbl_802C39E4[];

extern Fn801C3C40List *sprite_file_find_group(void *resource, s32 index);
extern void menu_sprites_draw_list_at(Fn801C3C40Draw *draw, f32 *position);

void menu_draw_number_sprites(f32 rgb, f32 *origin, u32 flags, u16 count, u32 value)
{
    Fn801C3C40Draw draw;
    u8 digits[10];
    f32 position[2];
    u8 *digit;
    u32 step;
    u32 limit;
    u32 column;
    s32 visible;
    u32 i;
    u32 kind;
    const Fn801C3C40Glyph *glyph;

    draw.flags = 1;
    draw.rgb = rgb;
    draw.alpha = 1.0f;
    visible = (flags & 0x8000) == 0x8000;
    draw.resource = lbl_803082D0.resource_08;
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
            glyph = &lbl_802C39E4[*digit + column];
            draw.list = sprite_file_find_group(lbl_803082D0.tables_14[glyph->slot], glyph->index);
            menu_sprites_draw_list_at(&draw, position);
            draw.z += 0.05f;
        }
    }
    position[0] = origin[0];
    draw.list = sprite_file_find_group(lbl_803082D0.tables_14[lbl_802C39E4[digits[0] + column].slot], lbl_802C39E4[digits[0] + column].index);
    menu_sprites_draw_list_at(&draw, position);
}
