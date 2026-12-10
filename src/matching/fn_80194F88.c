typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ResourceOffsetTable {
    u8 *base;
    u32 count;
    u32 *offsets;
} ResourceOffsetTable;

extern ResourceOffsetTable *field_menu_sprites2;
extern s16 lbl_8034711C;
extern s16 lbl_8034711E;

extern const f32 lbl_8034B478;
extern const f32 lbl_8034B47C;
extern const f32 lbl_8034B480;
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B488;
extern const f32 lbl_8034B48C;

extern void *sprite_file_find_group(ResourceOffsetTable *table, u32 index);
extern void field_sprite_group_queue(const void *source, s32 value,
                        f32 first, f32 second, f32 third);

void field_menu_draw_selection_marker(void *arg0)
{
    void *effect;
    u8 *object;

    object = (u8 *)arg0;

    effect = sprite_file_find_group(field_menu_sprites2, 0x5E);
    *(f32 *)((u8 *)effect + 0x14) =
        lbl_8034B478 + *(f32 *)(object + 0x2C);
    *(f32 *)((u8 *)effect + 0x18) =
        *(f32 *)(object + 0x30) - lbl_8034B47C;
    field_sprite_group_queue(effect, 0, lbl_8034B480, lbl_8034B484, lbl_8034B484);

    lbl_8034711E++;
    if (lbl_8034711E >= 0x3C) {
        lbl_8034711E = 0;
    }

    lbl_8034711C = lbl_8034711E / 4;
    if (lbl_8034711C <= 0xC) {
        f32 y;

        effect = sprite_file_find_group(field_menu_sprites2, 0x5F);
        *(f32 *)((u8 *)effect + 0x14) =
            lbl_8034B478 + *(f32 *)(object + 0x2C);
        y = *(f32 *)(object + 0x30) - lbl_8034B47C;
        *(f32 *)((u8 *)effect + 0x18) = y + lbl_8034711C;
        field_sprite_group_queue(effect, 0, lbl_8034B488, lbl_8034B484, lbl_8034B484);
    }

    effect = sprite_file_find_group(field_menu_sprites2, 0x60);
    *(f32 *)((u8 *)effect + 0x14) =
        lbl_8034B478 + *(f32 *)(object + 0x2C);
    *(f32 *)((u8 *)effect + 0x18) =
        *(f32 *)(object + 0x30) - lbl_8034B47C;
    field_sprite_group_queue(effect, 0, lbl_8034B48C, lbl_8034B484, lbl_8034B484);
}
