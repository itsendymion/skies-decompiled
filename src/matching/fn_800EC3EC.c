typedef signed short s16;
typedef float f32;

typedef struct Fn800EC3ECInput {
    char pad_00[0x38];
    f32 horizontal_38;
    char pad_3C[0x4];
    f32 vertical_40;
} Fn800EC3ECInput;

typedef struct Fn800EC3ECSelection {
    char pad_00[0x4];
    s16 horizontal_04;
    s16 vertical_06;
    char pad_08[0x70];
} Fn800EC3ECSelection;

extern const f32 sonar_map_column_edges[8];
extern const f32 sonar_map_row_bounds[9];
extern Fn800EC3ECSelection sonar_map_grid;

s16 sonar_map_cursor_from_position(Fn800EC3ECInput *input)
{
    s16 horizontal;
    s16 vertical;
    s16 index;

    vertical = 0;
    horizontal = 0;

    for (index = 0; index < 7; index++) {
        if (input->horizontal_38 > sonar_map_column_edges[index]) {
            break;
        }
        horizontal++;
    }

    for (index = 0; index < 8; index++) {
        if (input->vertical_40 > sonar_map_row_bounds[index]) {
            break;
        }
        vertical++;
    }

    sonar_map_grid.horizontal_04 = horizontal;
    sonar_map_grid.vertical_06 = vertical;
    return horizontal + vertical * 8;
}
