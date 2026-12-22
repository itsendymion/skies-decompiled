typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SonarMapSetupTween {
    u32 flags_00;
    u8 pad_04[0x4C];
} SonarMapSetupTween;

typedef struct SonarMapSetupState {
    u32 mode_00;
    u8 pad_04[0x4];
    s16 value_08;
    s16 active_0A;
    s16 cursor_0C;
    u8 pad_0E[0x1C96 - 0x0E];
    s16 selection_1C96;
    u8 vector_1C98[0x50];
    SonarMapSetupTween scalar_1CE8;
    u8 pad_1D38[0x4C38 - 0x1D38];
    u8 slots_4C38[0x120];
} SonarMapSetupState;

typedef struct SonarMapSetupGrid {
    s16 ready_00;
    u8 pad_02[0x12];
    s16 value_14;
    u8 pad_16[0x16];
    u8 cells_2C[8][9];
    s16 value_74;
    u8 pad_76[2];
} SonarMapSetupGrid;

typedef struct SonarMapSetupMarker {
    s16 shown_00;
    u8 pad_02[2];
    s32 row_04;
    s32 column_08;
} SonarMapSetupMarker;

typedef struct SonarMapSetupResource {
    u8 pad_00[0x20];
    void *table_20;
} SonarMapSetupResource;

typedef struct SonarMapSetupHandle {
    u8 pad_00[4];
    SonarMapSetupResource *resource_04;
} SonarMapSetupHandle;

extern char sonar_map_setup_path[];
extern SonarMapSetupHandle *sonar_map_model;
extern SonarMapSetupState *sonar_map_data;
extern SonarMapSetupGrid sonar_map_grid;
extern s16 sonar_map_cell_event_flags[8][9];
extern SonarMapSetupMarker sonar_map_markers[3];
extern u32 event_flag_bits[];
extern u8 script_byte_variables[];

extern SonarMapSetupHandle *model_load_with_textures(char *name);
extern void texture_cache_register_list(void *table);
extern void *memset(void *destination, int value, unsigned long size);
extern void stepped_values_start_four(void *tween, u32 frames, s32 mode, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f,
                        f32 g, f32 h);
extern void stepped_values_start_one(void *tween, u32 frames, s32 mode, f32 from, f32 to);

static inline s32 event_flag(u32 bit)
{
    u32 hit = event_flag_bits[bit >> 5] & (1 << (bit & 31));

    hit = hit != 0;
    return hit;
}

/* Sonar map set-up: loads /field/sonar.mld and registers its table. In mode 0
   it rebuilds the 8x9 grid, marking cells whose event flag (sonar_map_cell_event_flags,
   -1 = none) is set and the three story markers (word 0x33 bits 25..27), then
   starts the vector tween; mode 1 only starts the tween. Both then enter
   mode 2, reset the cursor fields, start the scalar tween and clear the
   state's slot table. The first marker test goes through event_flag (bit
   0x679) while the other two mask the loaded word, as in retail. */
void sonar_map_setup(void)
{
    s16 i;
    s16 j;
    u32 story;

    sonar_map_model = model_load_with_textures(sonar_map_setup_path);
    texture_cache_register_list(sonar_map_model->resource_04->table_20);
    if (sonar_map_data->mode_00 == 0) {
        memset(&sonar_map_grid, 0, sizeof(SonarMapSetupGrid));
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 9; j++) {
                if (sonar_map_cell_event_flags[i][j] != -1 && event_flag(sonar_map_cell_event_flags[i][j])) {
                    sonar_map_grid.cells_2C[i][j] |= 1;
                }
            }
        }
        sonar_map_grid.value_14 = (s8)script_byte_variables[0x2A];
        story = event_flag_bits[0x33];
        if (!event_flag(0x679)) {
            sonar_map_markers[0].shown_00 = 0;
        } else {
            sonar_map_markers[0].shown_00 = 1;
            sonar_map_grid.cells_2C[sonar_map_markers[0].row_04][sonar_map_markers[0].column_08] |= 0x41;
        }
        if (!(story & 0x04000000)) {
            sonar_map_markers[1].shown_00 = 0;
        } else {
            sonar_map_markers[1].shown_00 = 1;
            sonar_map_grid.cells_2C[sonar_map_markers[1].row_04][sonar_map_markers[1].column_08] |= 0x41;
        }
        if (!(story & 0x08000000)) {
            sonar_map_markers[2].shown_00 = 0;
        } else {
            sonar_map_markers[2].shown_00 = 1;
            sonar_map_grid.cells_2C[sonar_map_markers[2].row_04][sonar_map_markers[2].column_08] |= 0x41;
        }
        stepped_values_start_four(sonar_map_data->vector_1C98, 15, 0, 200.0f, -224.0f, 0.0f, 0.0f, 0.0f, -224.0f, 0.0f, 0.0f);
    } else if (sonar_map_data->mode_00 == 1) {
        stepped_values_start_four(sonar_map_data->vector_1C98, 15, 0, 200.0f, -224.0f, 0.0f, 0.0f, 0.0f, -224.0f, 0.0f, 0.0f);
    }
    sonar_map_data->mode_00 = 2;
    sonar_map_data->value_08 = 0;
    sonar_map_data->active_0A = sonar_map_grid.value_74;
    sonar_map_data->cursor_0C = -1;
    sonar_map_data->selection_1C96 = -1;
    stepped_values_start_one(&sonar_map_data->scalar_1CE8, 15, 0, 1.0f, 0.25f);
    sonar_map_data->scalar_1CE8.flags_00 |= 2;
    sonar_map_data->scalar_1CE8.flags_00 |= 4;
    memset(sonar_map_data->slots_4C38, 0, 0x120);
    sonar_map_grid.ready_00 = 1;
}
