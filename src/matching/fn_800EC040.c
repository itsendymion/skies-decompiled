typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SonarMapCursorExploreGrid {
    s16 ready_00;
    u8 pad_02[2];
    s16 row_04;
    s16 column_06;
    u8 pad_08[0x24];
    u8 cells_2C[8][9];
    s16 value_74;
    u8 pad_76[2];
} SonarMapCursorExploreGrid;

typedef struct SonarMapCursorExploreMarker {
    u16 shown_00;
    s32 row_04;
    s32 column_08;
} SonarMapCursorExploreMarker;

extern SonarMapCursorExploreGrid sonar_map_grid;

f32 sonar_map_column_edges[8] = {-50.0f, -150.0f, -250.0f, -350.0f, -450.0f, -550.0f, -650.0f, -750.0f};
f32 sonar_map_row_bounds[9] = {1042.0f, 936.0f, 830.0f, 724.0f, 618.0f, 512.0f, 406.0f, 300.0f, 0.0f};
s16 sonar_map_sprite_rects[10][4] = {
    {0x00, 0x00, 0x38, 0x38},
    {0x00, 0x38, 0x38, 0x38},
    {0x00, 0x70, 0x10, 0x10},
    {0x00, 0x80, 0x11, 0x11},
    {0x00, 0x90, 0x10, 0x10},
    {0x10, 0x70, 0x10, 0x10},
    {0x10, 0x80, 0x10, 0x10},
    {0x10, 0x90, 0x10, 0x10},
    {0x40, 0x00, 0xC0, 0xC0},
    {0x40, 0xC0, 0x78, 0x0E},
};
SonarMapCursorExploreMarker sonar_map_markers[3] = {
    {0, 4, 7},
    {0, 1, 4},
    {0, 7, 3},
};
u8 sonar_map_blocked_cells[8][9] = {
    {0x80, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80},
    {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80},
    {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x80, 0x80},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x80, 0x80},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
};
s16 sonar_map_cell_event_flags[8][9] = {
    {-1, -1, 0x68B, 0x68A, 0x689, 0x688, 0x687, 0x686, -1},
    {-1, 0x691, 0x690, 0x68F, -1, 0x68E, 0x68D, 0x68C, -1},
    {-1, 0x696, 0x695, 0x694, 0x693, 0x692, -1, -1, -1},
    {0x69C, 0x69B, 0x69A, 0x699, 0x698, 0x697, -1, -1, -1},
    {0x6A4, 0x6A3, 0x6A2, 0x6A1, 0x6A0, 0x69F, 0x69E, -1, 0x69D},
    {0x6AC, 0x6AB, -1, 0x6AA, 0x6A9, 0x6A8, 0x6A7, 0x6A6, 0x6A5},
    {-1, 0x6B4, 0x6B3, 0x6B2, 0x6B1, 0x6B0, 0x6AF, 0x6AE, 0x6AD},
    {-1, 0x6BB, 0x6BA, -1, 0x6B9, 0x6B8, 0x6B7, 0x6B6, 0x6B5},
};
extern u32 event_flag_bits[];
extern void sonar_map_cell_start_transition(s32 row, s32 column, s32 kind, s32 arg3);

static inline s16 is_open(SonarMapCursorExploreGrid *grid)
{
    u32 differs = sonar_map_blocked_cells[grid->row_04][grid->column_06];

    differs = differs != 0x80;
    return differs;
}

s16 sonar_map_cursor_explore(void)
{
    SonarMapCursorExploreGrid *grid = &sonar_map_grid;
    s16 found = -1;
    SonarMapCursorExploreMarker *marker;
    s16 row;
    s16 column;
    s16 i;
    s16 flag;
    s16 open;

    marker = sonar_map_markers;
    row = grid->row_04;
    column = grid->column_06;
    for (i = 0; i < 3; i++) {
        if (row == marker->row_04 && column == marker->column_08 && marker->shown_00 == 0) {
            marker->shown_00 = 1;
            found = i;
            switch (i) {
            case 0:
                event_flag_bits[0x33] |= 0x02000000U;
                break;
            case 1:
                event_flag_bits[0x33] |= 0x04000000U;
                break;
            case 2:
                event_flag_bits[0x33] |= 0x08000000U;
                break;
            }
        }
        marker++;
    }
    open = is_open(grid);
    if (open == 0) {
        found = -2;
    } else if (sonar_map_grid.cells_2C[grid->row_04][grid->column_06] == 0) {
        sonar_map_cell_start_transition(grid->row_04, grid->column_06, 1, 1);
    } else if (!(sonar_map_grid.cells_2C[grid->row_04][grid->column_06] & 1)) {
        sonar_map_cell_start_transition(grid->row_04, grid->column_06, 2, 1);
    }
    flag = sonar_map_cell_event_flags[grid->row_04][grid->column_06];
    if (flag != -1 && flag >= 0x686 && flag <= 0x6BB) {
        event_flag_bits[(u32)flag >> 5] |= 1 << (flag & 31);
    }
    return found;
}
