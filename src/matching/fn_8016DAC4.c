typedef struct GridDesc {
    float origin_x;
    float origin_y;
    float scale_x;
    float scale_y;
    float wrap_x;
    float wrap_y;
} GridDesc;

typedef struct GridCoord {
    float x;
    float y;
} GridCoord;

extern float math_round_toward_zero(float value);

void world_map_grid_cell_at(int *output, GridDesc *desc, float x, float y)
{
    GridCoord coord;

    coord.x = x - desc->origin_x;
    coord.y = y - desc->origin_y;

    if (0.0f < desc->wrap_x) {
        if (0.0f > coord.x) {
            coord.x = desc->wrap_x + coord.x;
        } else if (desc->wrap_x <= coord.x) {
            coord.x -= desc->wrap_x;
        }

        if (0.0f > coord.y) {
            coord.y = desc->wrap_y + coord.y;
        } else if (desc->wrap_y <= coord.y) {
            coord.y -= desc->wrap_y;
        }
    }

    output[0] = (int)math_round_toward_zero(coord.x / desc->scale_x);
    output[1] = (int)math_round_toward_zero(coord.y / desc->scale_y);
}
