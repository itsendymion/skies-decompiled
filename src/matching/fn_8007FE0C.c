typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Work {
    u8 pad_00[0x0C];
    s8 x_0C;
    s8 y_0D;
    u8 pad_0E[0x06];
    s8 count_14;
    s8 cursor_15;
    u8 pad_16;
    s8 pairs_17[0x25];
} Work;

void battle_piece_path_skip_straight_run(Work *work)
{
    s8 index;
    s8 dx;
    s8 dy;
    s32 i;
    s32 k;
    s32 ex;
    s32 ey;
    s8 bx;
    s8 by;
    s8 ddy;
    s8 ddx;
    s8 px;
    s8 py;
    s8 first;

    index = work->cursor_15;
    px = work->x_0C;
    py = work->y_0D;
    first = work->pairs_17[index * 2];
    if (first == -1) {
        return;
    }
    i = k = 0;
    dx = first - px;
    dy = work->pairs_17[index * 2 + 1] - py;
    for (; i <= 10; i++) {
        if (work->pairs_17[(index + i + 1) * 2] == -1) {
            break;
        }
        ex = (s8)(work->pairs_17[(index + i + 1) * 2] - px);
        ey = (s8)(work->pairs_17[(index + i + 1) * 2 + 1] - py);
        if (ex != dx * (i + 2) || ey != dy * (i + 2)) {
            bx = work->pairs_17[(index + i) * 2];
            by = work->pairs_17[(index + i) * 2 + 1];
            ddx = work->pairs_17[(index + i) * 2 + 2] - bx;
            ddy = work->pairs_17[(index + i) * 2 + 3] - by;
            if (dx == ddx || dy == ddy) {
                for (k = 1; k <= 20; k++) {
                    if (work->pairs_17[(index + i + k + 1) * 2] == -1) {
                        break;
                    }
                    ey = (s8)(work->pairs_17[(index + i + k + 1) * 2 + 1] - by);
                    ex = (s8)(work->pairs_17[(index + i + k + 1) * 2] - bx);
                    if (ex != ddx * (k + 2) || ey != ddy * (k + 2)) {
                        break;
                    }
                }
            }
            break;
        }
    }
    work->cursor_15 = index + i + k;
}
