typedef signed char s8;
typedef signed int s32;
typedef float f32;

typedef struct Fn80018178Vec {
    f32 x;
    f32 y;
    f32 z;
} Fn80018178Vec;

typedef struct Fn80018178Grid {
    s8 header[0x14];
    s8 cell[9][9];
} Fn80018178Grid;

extern Fn80018178Grid battle_state;

extern s32 point_in_triangle_xz(void *a, void *b, void *c, Fn80018178Vec *point);

s32 battle_grid_collect_triangle(void *a, void *b, void *c, s8 *output) {
    s8 row;
    s32 count = 0;
    s8 id;
    s8 column;
    s8 i;
    Fn80018178Vec point;

    for (i = 0; i < 14; i++) {
        output[i] = -1;
    }

    for (row = 0; row < 9; row++) {
        f32 z = 15.0f * row + 7.5f - 67.5f;

        for (column = 0; column < 9; column++) {
            id = battle_state.cell[column][row];
            if (id >= 0) {
                point.z = z;
                point.x = 15.0f * column + 7.5f - 67.5f;
                point.y = 0.0f;
                if (point_in_triangle_xz(a, b, c, &point)) {
                    for (i = 0; i < 14; i++) {
                        if (output[i] < 0) {
                            output[i] = id;
                            count++;
                            break;
                        }
                        if (id == output[i]) {
                            break;
                        }
                    }
                }
            }
        }
    }
    return count;
}
