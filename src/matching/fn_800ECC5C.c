typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Fn800ECC5CRecord {
    s16 kind_00;
    u8 pad_02[0x0A];
    f32 value_0C;
    u8 pad_10[0x0C];
    f32 alpha_1C;
    u8 pad_20[4];
    u32 color_24;
    u8 pad_28[0x24];
} Fn800ECC5CRecord;

typedef struct Fn800ECC5CTween {
    u8 pad_00[0x50];
} Fn800ECC5CTween;

typedef struct Fn800ECC5CPanel {
    Fn800ECC5CRecord frame_000;
    Fn800ECC5CRecord footer_04C;
    Fn800ECC5CRecord header_098;
    Fn800ECC5CRecord tabs_0E4[10];
    Fn800ECC5CRecord cursor_3DC;
    Fn800ECC5CRecord rows_428[9];
    u8 pad_6D4[0x4C];
    Fn800ECC5CRecord cells_720[8][9];
} Fn800ECC5CPanel;

typedef struct Fn800ECC5CState {
    u8 pad_0000[0x1D38];
    Fn800ECC5CTween row_tweens_1D38[9];
    u8 pad_2008[0x50];
    Fn800ECC5CTween cell_tweens_2058[8][9];
    Fn800ECC5CRecord icons_36D8[8][9];
} Fn800ECC5CState;

typedef struct Fn800ECC5CRect {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} Fn800ECC5CRect;

typedef struct Fn800ECC5CSelection {
    u8 pad_00[0x14];
    u16 count_14;
} Fn800ECC5CSelection;

extern Fn800ECC5CPanel *sonar_map_sprite_data;
extern Fn800ECC5CState *sonar_map_data;
extern Fn800ECC5CSelection sonar_map_grid;
extern Fn800ECC5CRect sonar_map_sprite_rects[10];
u32 sonar_map_bar_colours[10] = {0xFFFF0000, 0xFFFF0000, 0xFFFF8000, 0xFFFF8000, 0xFFFF8080, 0xFFFF8080, 0xFFFFFF80, 0xFFFFFF80, 0xFFFFFFFF, 0xFFFFFFFF};

extern void plain_sprite_set_placement(Fn800ECC5CRecord *record, f32 depth, f32 x, f32 y, f32 width, f32 height,
                        f32 left, f32 top);
extern void stepped_values_start_one(Fn800ECC5CTween *tween, u32 duration, s32 delay, f32 start, f32 end);

void sonar_map_sprites_setup(void)
{
    f32 depth;
    s16 row;
    s16 column;

    depth = -8.0f;
    plain_sprite_set_placement(&sonar_map_sprite_data->frame_000, depth, sonar_map_sprite_rects[8].x, sonar_map_sprite_rects[8].y,
                sonar_map_sprite_rects[8].width, sonar_map_sprite_rects[8].height, 448.0f, 256.0f);
    sonar_map_sprite_data->frame_000.alpha_1C = 0.8f;
    for (row = 0; row < 8; row++) {
        for (column = 0; column < 9; column++) {
            depth += 0.02f;
            plain_sprite_set_placement(&sonar_map_data->icons_36D8[row][column], depth, sonar_map_sprite_rects[3].x, sonar_map_sprite_rects[3].y,
                        sonar_map_sprite_rects[3].width, sonar_map_sprite_rects[3].height, 476.0f, 270.0f);
            sonar_map_data->icons_36D8[row][column].alpha_1C = 0.0f;
        }
    }
    for (row = 0; row < 8; row++) {
        for (column = 0; column < 9; column++) {
            depth += 0.02f;
            plain_sprite_set_placement(&sonar_map_sprite_data->cells_720[row][column], depth, sonar_map_sprite_rects[3].x, sonar_map_sprite_rects[3].y,
                        sonar_map_sprite_rects[3].width, sonar_map_sprite_rects[3].height, 476.0f, 270.0f);
            stepped_values_start_one(&sonar_map_data->cell_tweens_2058[row][column], 1, 0, 0.8f, 0.8f);
        }
    }
    for (row = 0; row < 10; row++) {
        depth += 0.02f;
        plain_sprite_set_placement(&sonar_map_sprite_data->tabs_0E4[row], depth, sonar_map_sprite_rects[1].x, sonar_map_sprite_rects[1].y,
                    sonar_map_sprite_rects[1].width, sonar_map_sprite_rects[1].height, 474.0f, 268.0f);
        sonar_map_sprite_data->tabs_0E4[row].kind_00 = 0;
        sonar_map_sprite_data->tabs_0E4[row].alpha_1C = 0.8f;
    }
    depth += 0.02f;
    plain_sprite_set_placement(&sonar_map_sprite_data->header_098, depth, sonar_map_sprite_rects[0].x, sonar_map_sprite_rects[0].y,
                sonar_map_sprite_rects[0].width, sonar_map_sprite_rects[0].height, 474.0f, 268.0f);
    sonar_map_sprite_data->header_098.alpha_1C = 0.8f;
    depth += 0.02f;
    plain_sprite_set_placement(&sonar_map_sprite_data->cursor_3DC, depth, sonar_map_sprite_rects[9].x, sonar_map_sprite_rects[9].y,
                sonar_map_sprite_rects[9].width, sonar_map_sprite_rects[9].height, 485.0f, 434.0f);
    column = 0;
    for (row = 9; row >= 0; row--, column++) {
        depth += 0.02f;
        plain_sprite_set_placement(&sonar_map_sprite_data->rows_428[column], depth, sonar_map_sprite_rects[7].x, sonar_map_sprite_rects[7].y,
                    sonar_map_sprite_rects[7].width, sonar_map_sprite_rects[7].height, (f32)(row * 8 + 523), 437.0f);
        sonar_map_sprite_data->tabs_0E4[row].kind_00 = 0;
        sonar_map_sprite_data->tabs_0E4[row].alpha_1C = 0.8f;
        sonar_map_sprite_data->rows_428[column].color_24 = sonar_map_bar_colours[column];
        if (column < sonar_map_grid.count_14) {
            stepped_values_start_one(&sonar_map_data->row_tweens_1D38[column], 1, 0, 1.0f, 1.0f);
        } else {
            stepped_values_start_one(&sonar_map_data->row_tweens_1D38[column], 1, 0, 0.0f, 0.0f);
        }
    }
    plain_sprite_set_placement(&sonar_map_sprite_data->footer_04C, -3.0f, sonar_map_sprite_rects[4].x, sonar_map_sprite_rects[4].y,
                sonar_map_sprite_rects[4].width, sonar_map_sprite_rects[4].height, 476.0f, 270.0f);
    sonar_map_sprite_data->footer_04C.alpha_1C = 0.8f;
}
