typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SonarMapMarkAroundCursorGrid {
    s16 ready_00;
    u8 pad_02[2];
    s16 row_04;
    s16 column_06;
    u8 pad_08[0x24];
    u8 cells_2C[8][9];
    s16 value_74;
    u8 pad_76[2];
} SonarMapMarkAroundCursorGrid;

typedef struct SonarMapMarkAroundCursorMarker {
    u16 shown_00;
    u8 pad_02[2];
    s32 row_04;
    s32 column_08;
} SonarMapMarkAroundCursorMarker;

typedef struct SonarMapMarkAroundCursorState {
    u8 pad_0000[0x1C94];
    s16 ping_1C94;
    s16 selection_1C96;
} SonarMapMarkAroundCursorState;

extern SonarMapMarkAroundCursorGrid sonar_map_grid;
extern SonarMapMarkAroundCursorMarker sonar_map_markers[3];
extern SonarMapMarkAroundCursorState *sonar_map_data;

extern void sonar_map_cell_start_transition(s16 horizontal, s16 vertical, u32 flags, s32 delay);
void sonar_map_mark_around_cursor(void)
{
    SonarMapMarkAroundCursorGrid *grid;
    SonarMapMarkAroundCursorMarker *marker;
    s16 i;
    s16 j;
    s16 k;
    s16 row;
    s16 column;
    s16 near;

    grid = &sonar_map_grid;
    near = 0;
    for (i = 0; i < 3; i++) {
        row = i + (grid->row_04 - 1);
        if (row < 0 || row >= 8) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            marker = sonar_map_markers;
            column = j + (grid->column_06 - 1);
            for (k = 0; k < 3; k++) {
                if (row == marker->row_04 && column == marker->column_08 && marker->shown_00 == 0) {
                    near = 1;
                    sonar_map_data->selection_1C96 = 0x5B;
                }
                marker++;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        row = i + (grid->row_04 - 1);
        if (row < 0 || row >= 8) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            column = j + (grid->column_06 - 1);
            if (column < 0 || column >= 9) {
                continue;
            }
            if (sonar_map_grid.cells_2C[row][column] & 3) {
                sonar_map_cell_start_transition(row, column, 2, 0x5B);
            } else if (sonar_map_grid.cells_2C[row][column] & 4) {
                sonar_map_cell_start_transition(row, column, 4, 0x5B);
            } else if (near == 1) {
                sonar_map_cell_start_transition(row, column, 8, 0x5B);
            } else {
                sonar_map_cell_start_transition(row, column, 4, 0x5B);
            }
        }
    }
    sonar_map_data->ping_1C94 = 0x5B;
}
