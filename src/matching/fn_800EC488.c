typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SonarMapLayoutSpritesSprite {
    s16 shown_00;
    u8 pad_02[0xA];
    f32 value_0C;
    u8 pad_10[0xC];
    f32 value_1C;
    u8 pad_20[4];
    u32 color_24;
    u8 pad_28[0xC];
    f32 u0_34;
    f32 v0_38;
    f32 u1_3C;
    f32 v1_40;
    f32 x_44;
    f32 y_48;
} SonarMapLayoutSpritesSprite;

typedef struct SonarMapLayoutSpritesSprites {
    SonarMapLayoutSpritesSprite frame_000;
    SonarMapLayoutSpritesSprite cursor_04C;
    SonarMapLayoutSpritesSprite marker_098;
    SonarMapLayoutSpritesSprite items_0E4[10];
    SonarMapLayoutSpritesSprite panel_3DC;
    SonarMapLayoutSpritesSprite labels_428[10];
    SonarMapLayoutSpritesSprite cells_720[8][9];
} SonarMapLayoutSpritesSprites;

typedef struct SonarMapLayoutSpritesTween {
    u32 flags_00;
    u8 pad_04[0x30];
    f32 x_34;
    f32 y_38;
    u8 pad_3C[0x14];
} SonarMapLayoutSpritesTween;

typedef struct SonarMapLayoutSpritesSlot {
    u8 active_00;
    u8 pad_01[3];
} SonarMapLayoutSpritesSlot;

typedef struct SonarMapLayoutSpritesState {
    u8 pad_0000[0x1C98];
    SonarMapLayoutSpritesTween vector_1C98;
    SonarMapLayoutSpritesTween scalar_1CE8;
    SonarMapLayoutSpritesTween items_1D38[10];
    SonarMapLayoutSpritesTween cells_2058[8][9];
    SonarMapLayoutSpritesSprite overlays_36D8[8][9];
    SonarMapLayoutSpritesSlot slots_4C38[8][9];
} SonarMapLayoutSpritesState;

typedef struct SonarMapLayoutSpritesGrid {
    s16 ready_00;
    u8 pad_02[2];
    s16 horizontal_04;
    s16 vertical_06;
    u8 pad_08[0xC];
    u16 value_14;
    u16 count_16;
    u16 entries_18[10];
    u8 cells_2C[8][9];
    s16 value_74;
    u8 pad_76[2];
} SonarMapLayoutSpritesGrid;

typedef struct SonarMapLayoutSpritesResource {
    u8 pad_00[0x20];
    void *table_20;
} SonarMapLayoutSpritesResource;

typedef struct SonarMapLayoutSpritesHandle {
    u8 pad_00[4];
    SonarMapLayoutSpritesResource *resource_04;
} SonarMapLayoutSpritesHandle;

typedef struct SonarMapLayoutSpritesClock {
    u8 pad_00[0x48];
    s32 tick_48;
} SonarMapLayoutSpritesClock;

extern SonarMapLayoutSpritesHandle *sonar_map_model;
extern SonarMapLayoutSpritesSprites *sonar_map_sprite_data;
extern SonarMapLayoutSpritesState *sonar_map_data;
extern SonarMapLayoutSpritesClock *player_actor;
extern SonarMapLayoutSpritesGrid sonar_map_grid;
extern s16 sonar_map_sprite_rects[10][4];
extern u8 sonar_map_blocked_cells[8][9];

extern void plain_sprite_set_offset(SonarMapLayoutSpritesSprite *sprite, f32 x, f32 y);
extern void plain_sprite_set_rectangle(SonarMapLayoutSpritesSprite *sprite, f32 u0, f32 v0, f32 u1, f32 v1);
extern void plain_sprite_draw(void *table, SonarMapLayoutSpritesSprite *sprite);

static inline void fn_800EC488_uv(SonarMapLayoutSpritesSprite *sprite, s16 *rect)
{
    plain_sprite_set_rectangle(sprite, rect[0], rect[1], rect[2], rect[3]);
}

/* Picks the cell icon from its flags (2, 1, 4, otherwise the plain icon),
   colours flag-0x40 cells 0xFFFF0000; returns 0 for an empty cell. */
static inline s32 fn_800EC488_cell_icon(SonarMapLayoutSpritesSprite *sprite, s8 flags)
{
    if (flags != 0) {
        if (flags & 2) {
            fn_800EC488_uv(sprite, sonar_map_sprite_rects[5]);
        } else if (flags & 1) {
            fn_800EC488_uv(sprite, sonar_map_sprite_rects[6]);
        } else if (flags & 4) {
            fn_800EC488_uv(sprite, sonar_map_sprite_rects[3]);
        } else {
            fn_800EC488_uv(sprite, sonar_map_sprite_rects[2]);
        }
        if (flags & 0x40) {
            sprite->color_24 = 0xFFFF0000;
        }
        return 1;
    }
    return 0;
}

/* Positions a sprite relative to the map origin tween and binds the map
   texture table. */
static inline void fn_800EC488_place(SonarMapLayoutSpritesSprite *sprite, f32 x, f32 y)
{
    plain_sprite_set_offset(sprite, x + sonar_map_data->vector_1C98.x_34, y + sonar_map_data->vector_1C98.y_38);
    plain_sprite_draw(sonar_map_model->resource_04->table_20, sprite);
}

/* Sonar map draw (companion of the set-up sonar_map_setup): places the frame and
   panel (panel colour 0xFFFF0000 while the grid value_14 is 0), the ten item
   labels, the collected-item markers (packed cell index: x = index % 8,
   y = index / 8), every visible sonar cell with its flag icon plus any active
   overlay, then the pulsing cursor (alpha 0xFFFF - tick % 0xFFFF) and the
   selection marker. `i` doubles as the horizontal cell index. */
void sonar_map_layout_sprites(void)
{
    SonarMapLayoutSpritesSprite *sprite;
    s16 i;
    s16 vertical;

    fn_800EC488_place(&sonar_map_sprite_data->frame_000, 448.0f, 256.0f);
    if (sonar_map_grid.value_14 == 0) {
        sonar_map_sprite_data->panel_3DC.color_24 = 0xFFFF0000;
    }
    fn_800EC488_place(&sonar_map_sprite_data->panel_3DC, 485.0f, 434.0f);

    for (i = 0; i < 10; i++) {
        sonar_map_sprite_data->labels_428[i].value_1C = sonar_map_data->items_1D38[i].x_34;
        fn_800EC488_place(&sonar_map_sprite_data->labels_428[i], (f32)(i * 8 + 0x20B), 437.0f);
    }

    for (i = 0; i < 10; i++) {
        if (i < sonar_map_grid.count_16) {
            sonar_map_sprite_data->items_0E4[i].shown_00 = 1;
            sonar_map_sprite_data->items_0E4[i].x_44 = (sonar_map_grid.entries_18[i] % 8) * 18 + 0x1C8;
            sonar_map_sprite_data->items_0E4[i].y_48 = (sonar_map_grid.entries_18[i] / 8) * 18 + 0xFA;
        }
        sprite = &sonar_map_sprite_data->items_0E4[i];
        sprite->x_44 += sonar_map_data->vector_1C98.x_34;
        sprite->y_48 += sonar_map_data->vector_1C98.y_38;
        plain_sprite_draw(sonar_map_model->resource_04->table_20, sprite);
    }

    for (i = 0; i < 8; i++) {
        for (vertical = 0; vertical < 9; vertical++) {
            if (sonar_map_blocked_cells[i][vertical] != 0x80) {
                if (fn_800EC488_cell_icon(&sonar_map_sprite_data->cells_720[i][vertical],
                                          sonar_map_grid.cells_2C[i][vertical]) == 1) {
                    sonar_map_sprite_data->cells_720[i][vertical].value_1C =
                        sonar_map_data->cells_2058[i][vertical].x_34;
                    fn_800EC488_place(&sonar_map_sprite_data->cells_720[i][vertical], (f32)(i * 18 + 0x1DC),
                                      (f32)(vertical * 18 + 0x10E));
                }
                if (sonar_map_data->slots_4C38[i][vertical].active_00 != 0) {
                    fn_800EC488_place(&sonar_map_data->overlays_36D8[i][vertical], (f32)(i * 18 + 0x1DC),
                                      (f32)(vertical * 18 + 0x10E));
                }
            }
        }
    }

    sonar_map_sprite_data->cursor_04C.value_0C = 0xFFFF - player_actor->tick_48 % 0xFFFF;
    fn_800EC488_place(&sonar_map_sprite_data->cursor_04C, (f32)(sonar_map_grid.horizontal_04 * 18 + 0x1DC),
                      (f32)(sonar_map_grid.vertical_06 * 18 + 0x10E));
    sonar_map_sprite_data->marker_098.value_1C = sonar_map_data->scalar_1CE8.x_34;
    fn_800EC488_place(&sonar_map_sprite_data->marker_098, (f32)(sonar_map_grid.horizontal_04 * 18 + 0x1C8),
                      (f32)(sonar_map_grid.vertical_06 * 18 + 0xFA));
}
