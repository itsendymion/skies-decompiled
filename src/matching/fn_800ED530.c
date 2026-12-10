typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct SelectionState {
    s16 active_00;
    u8 pad_02[0x02];
    s16 horizontal_04;
    s16 vertical_06;
    u8 pad_08[0x24];
    u8 table_2C[8][9];
    s16 saved_74;
} SelectionState;

typedef struct CellState {
    s8 flags_00;
    u8 pad_01[0x1B];
    f32 field_1C;
    u8 pad_20[0x04];
    s32 status_24;
    u8 pad_28[0x0C];
    f32 field_34;
    f32 field_38;
    f32 field_3C;
    f32 field_40;
    u8 pad_44[0x08];
} CellState;

typedef struct TransitionState {
    u8 bytes[0x50];
} TransitionState;

typedef struct SceneState {
    u8 pad_0000[0x2058];
    TransitionState transitions[8][9];
    CellState cells[8][9];
    struct { u8 flags; u8 pad; u16 delay; } pending[8][9];
} SceneState;

extern SelectionState sonar_map_grid;
extern SceneState *sonar_map_data;
extern const s16 sonar_map_sprite_rects[];
extern const f32 lbl_80349820;
extern const f32 lbl_8034982C;

extern void plain_sprite_set_rectangle(CellState *record, f32 a, f32 b, f32 c, f32 d);
extern void stepped_values_start_one(
    TransitionState *record,
    u32 duration,
    s32 delay,
    f32 start,
    f32 end
);

static inline void start_cell_transition(s16 horizontal, s16 vertical, u32 flags, s32 delay)
{
    u8 low_flags;
    u32 raw_flags;
    s32 x;
    s32 y;
    signed char cell_flags;
    CellState *cell;
    TransitionState *transition;

    low_flags = (u8)flags;
    raw_flags = flags;

    if ((low_flags & 4) != 0 && (sonar_map_grid.table_2C[horizontal][vertical] & 4) != 0) {
        return;
    }
    if ((low_flags & 8) != 0 && (sonar_map_grid.table_2C[horizontal][vertical] & 8) != 0) {
        return;
    }
    if ((low_flags & 2) != 0 && (sonar_map_grid.table_2C[horizontal][vertical] & 2) != 0) {
        return;
    }

    x = horizontal;
    y = vertical;
    sonar_map_data->pending[x][y].flags = sonar_map_grid.table_2C[x][y];
    sonar_map_data->pending[x][y].delay = delay + 16;
    cell = &sonar_map_data->cells[x][y];
    cell_flags = sonar_map_data->pending[x][y].flags;
    if (cell_flags != 0) {
        if ((cell_flags & 2) != 0) {
            plain_sprite_set_rectangle(cell,
                        (f32)sonar_map_sprite_rects[20],
                        (f32)sonar_map_sprite_rects[21],
                        (f32)sonar_map_sprite_rects[22],
                        (f32)sonar_map_sprite_rects[23]);
        } else if ((cell_flags & 1) != 0) {
            plain_sprite_set_rectangle(cell,
                        (f32)sonar_map_sprite_rects[24],
                        (f32)sonar_map_sprite_rects[25],
                        (f32)sonar_map_sprite_rects[26],
                        (f32)sonar_map_sprite_rects[27]);
        } else if ((cell_flags & 4) != 0) {
            plain_sprite_set_rectangle(cell,
                        (f32)sonar_map_sprite_rects[12],
                        (f32)sonar_map_sprite_rects[13],
                        (f32)sonar_map_sprite_rects[14],
                        (f32)sonar_map_sprite_rects[15]);
        } else {
            plain_sprite_set_rectangle(cell,
                        (f32)sonar_map_sprite_rects[8],
                        (f32)sonar_map_sprite_rects[9],
                        (f32)sonar_map_sprite_rects[10],
                        (f32)sonar_map_sprite_rects[11]);
        }

        if ((cell_flags & 0x40) != 0) {
            cell->status_24 = 0xFFFF0000;
        }
    }

    sonar_map_data->cells[x][y].field_1C = lbl_8034982C;
    transition = &sonar_map_data->transitions[x][y];
    sonar_map_grid.table_2C[x][y] |= raw_flags;
    stepped_values_start_one(transition, 16, (u16)delay, lbl_80349820, lbl_8034982C);
}

void sonar_map_cell_start_transition(s16 horizontal, s16 vertical, u32 flags, s32 delay)
{
    start_cell_transition(horizontal, vertical, flags, delay);
}

