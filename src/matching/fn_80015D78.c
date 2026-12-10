typedef signed char s8;
typedef signed short s16;

extern int battle_area_query_triangle(void *arg0, s8 *values, s8 debug, float spread);
extern void battle_area_query_lanes(void *arg0, s8 *values, s16 arg2, s16 arg3);
extern int battle_grid_scan_for_tile_at_side(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);

int battle_area_query_dispatch(void *arg0, s16 value, s16 arg2, s16 arg3, s16 arg4, s16 mode, float spread)
{
    s8 values[14];
    s8 index;

    for (index = 0; index < 14; index++) {
        values[index] = -1;
    }

    switch (mode) {
    case 0:
        battle_area_query_lanes(arg0, values, arg2, 2);
        break;
    case 1:
        return battle_grid_scan_for_tile_at_side(arg0, 0, value, arg3, arg4);
    case 2:
        return battle_grid_scan_for_tile_at_side(arg0, 1, value, arg3, arg4);
    case 3:
        battle_area_query_triangle(arg0, values, 0, spread);
        break;
    default:
        break;
    }

    for (index = 0; index < 14; index++) {
        if (values[index] == value) {
            return 1;
        }
    }

    return 0;
}
