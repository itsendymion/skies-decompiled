typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SonarMapLockModeObject {
    u32 flags_00;
    u8 pad_04[0x4C];
} SonarMapLockModeObject;

typedef struct SonarMapLockModeCell {
    u8 flag_00;
    u8 pad_01;
    u16 timer_02;
} SonarMapLockModeCell;

typedef struct SonarMapLockModeState {
    u8 pad_0000[0x0A];
    s16 active_0A;
    s16 mode_0C;
    u8 pad_000E[0x1C86];
    s16 counter_1C94;
    s16 timer_1C96;
    SonarMapLockModeObject cursor_1C98;
    SonarMapLockModeObject frame_1CE8;
    SonarMapLockModeObject items_1D38[10];
    SonarMapLockModeObject grid_2058[8][9];
    u8 pad_36D8[0x1560];
    SonarMapLockModeCell cells_4C38[8][9];
} SonarMapLockModeState;

typedef struct SonarMapLockModeOwner {
    u8 pad_00[0x19];
    u8 state_19;
} SonarMapLockModeOwner;

typedef struct SonarMapLockModeSelection {
    u8 pad_00[2];
    s16 result_02;
    u8 pad_04[4];
    f32 depth_08;
    u8 pad_0C[8];
    u16 count_14;
    u16 index_16;
    u16 slots_18[1];
} SonarMapLockModeSelection;

typedef struct SonarMapLockModeController {
    u8 pad_00[8];
    u32 buttons_08;
} SonarMapLockModeController;

typedef struct SonarMapLockModeCamera {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
} SonarMapLockModeCamera;

typedef struct SonarMapLockModeHud {
    u8 pad_00[0x2A];
    u8 count_2A;
} SonarMapLockModeHud;

extern SonarMapLockModeSelection sonar_map_grid;
extern SonarMapLockModeHud script_byte_variables;
extern SonarMapLockModeController *pad_record_table[];
extern void *sonar_pulse_sound;
extern void *sonar_lock_sound_handle;
extern SonarMapLockModeState *sonar_map_data;
extern SonarMapLockModeOwner *sonar_map_task;
extern SonarMapLockModeCamera *player_actor;
extern s32 reset_in_progress;
__declspec(section ".sdata2") extern const char sonar_map_lock_entry_name[];
__declspec(section ".sdata2") extern const char sonar_map_commit_entry_name[];

extern s16 sonar_map_cursor_from_position(SonarMapLockModeCamera *camera);
extern s16 sonar_map_cursor_explore(void);
extern void sonar_map_mark_around_cursor(void);
extern void sonar_map_layout_sprites(void);
extern void *script_entry_select_name(const char *name);
extern void *sound_effect_play(s32 priority, s8 index, s8 variant);
extern void stepped_values_start_one(f32 x, f32 y, SonarMapLockModeObject *object, s32 mode, s32 flag);
extern void stepped_values_advance_four(SonarMapLockModeObject *object);

static inline s16 any_selected(SonarMapLockModeState *state)
{
    s16 row;
    s16 column;

    for (row = 0; row < 8; row++) {
        for (column = 0; column < 9; column++) {
            if (state->grid_2058[row][column].flags_00 & 1) {
                return 1;
            }
        }
    }
    if (state->counter_1C94 > 0) {
        return 1;
    }
    return 0;
}

static inline void tick_cells(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 9; j++) {
            if (sonar_map_data->cells_4C38[i][j].timer_02 != 0) {
                sonar_map_data->cells_4C38[i][j].timer_02--;
            } else {
                sonar_map_data->cells_4C38[i][j].flag_00 = 0;
                sonar_map_data->cells_4C38[i][j].timer_02 = 0;
            }
        }
    }
}

/* Lock in the chosen mode; -1 (nothing chosen) falls back to mode 3. */
static inline void commit_mode(s16 selected)
{
    sonar_map_data->active_0A = 1;
    sonar_map_task->state_19 = 2;
    script_entry_select_name(sonar_map_commit_entry_name);
    if (selected == -1) {
        sonar_map_data->mode_0C = 3;
    } else {
        sonar_map_data->mode_0C = selected;
    }
}

s32 sonar_map_lock_mode(void)
{
    s16 result;
    s16 found;
    s16 selected;
    s16 row;
    s16 column;

    if (reset_in_progress == 1) {
        return 4;
    }
    result = 2;
    sonar_map_grid.result_02 = sonar_map_cursor_from_position(player_actor);
    if (sonar_map_task->state_19 != 2) {
        if (pad_record_table[0]->buttons_08 & 0x200) {
            if (sonar_map_grid.count_14 != 0) {
                found = any_selected(sonar_map_data);
                if (found == 0) {
                    sonar_pulse_sound = sound_effect_play(0xE, 5, 2);
                    sonar_map_grid.slots_18[sonar_map_grid.index_16] = sonar_map_grid.result_02;
                    sonar_map_grid.index_16++;
                    sonar_map_grid.count_14--;
                    script_byte_variables.count_2A = sonar_map_grid.count_14;
                    stepped_values_start_one(1.0f, 0.0f,
                                &sonar_map_data->items_1D38[sonar_map_grid.count_14], 0xF, 0);
                    sonar_map_mark_around_cursor();
                    script_entry_select_name(sonar_map_lock_entry_name);
                }
            }
        } else if (pad_record_table[0]->buttons_08 & 0x100) {
            if (sonar_map_data->cursor_1C98.flags_00 & 1) {
                found = 1;
            } else if (sonar_map_data->active_0A == 1) {
                found = 1;
            } else {
                found = 0;
            }
            if (found == 0) {
                selected = sonar_map_cursor_explore();
                if (selected == -1) {
                    result = 3;
                    commit_mode(selected);
                } else if (selected != -2) {
                    commit_mode(selected);
                }
            }
        }
    }
    stepped_values_advance_four(&sonar_map_data->cursor_1C98);
    stepped_values_advance_four(&sonar_map_data->frame_1CE8);
    for (row = 0; row < 10; row++) {
        stepped_values_advance_four(&sonar_map_data->items_1D38[row]);
    }
    for (row = 0; row < 8; row++) {
        for (column = 0; column < 9; column++) {
            stepped_values_advance_four(&sonar_map_data->grid_2058[row][column]);
        }
    }
    tick_cells();
    sonar_map_grid.depth_08 = player_actor->x_38;
    sonar_map_grid.depth_08 = player_actor->y_3C;
    sonar_map_grid.depth_08 = player_actor->z_40;
    sonar_map_layout_sprites();
    if (sonar_map_data->counter_1C94 > 0) {
        sonar_map_data->counter_1C94--;
    }
    if (sonar_map_data->timer_1C96 >= 0) {
        if (sonar_map_data->timer_1C96 == 0) {
            sonar_map_data->timer_1C96 = -1;
            sonar_lock_sound_handle = sound_effect_play(0xE, 5, 3);
        } else {
            sonar_map_data->timer_1C96--;
        }
    }
    return result;
}
