typedef signed int s32;
typedef float f32;

typedef struct Fn800F0C68Pair {
    f32 x;
    f32 y;
} Fn800F0C68Pair;

typedef struct Fn800F0C68List {
    s32 count_00;
    Fn800F0C68Pair points_04[1];
} Fn800F0C68List;

typedef struct Fn800F0C68Object {
    char pad_00[0x20C];
    s32 remaining_20C;
    char pad_210[0x4C];
    void *shape_25C;
    Fn800F0C68List *current_260;
    Fn800F0C68List *target_264;
} Fn800F0C68Object;

extern void route_path_fill_scales(void *shape, Fn800F0C68Pair *points, s32 count);

s32 route_points_morph_step(Fn800F0C68Object *object)
{
    s32 moved = 0;
    Fn800F0C68List *current;
    s32 remaining = object->remaining_20C;
    Fn800F0C68Pair *point;
    Fn800F0C68Pair *goal;
    f32 divisor;
    s32 n;

    if (remaining > 0) {
        divisor = (f32)remaining;
        current = object->current_260;
        goal = object->target_264->points_04;
        point = current->points_04;
        object->remaining_20C = remaining - 1;
        if (remaining - 1 > 0) {
            n = current->count_00;
            moved = 1;
            do {
                n--;
                point->x = point->x + (goal->x - point->x) / divisor;
                point->y = point->y + (goal->y - point->y) / divisor;
                goal++;
                point++;
            } while (n > 0);
        } else {
            n = current->count_00;
            do {
                n--;
                point->x = goal->x;
                point->y = goal->y;
                goal++;
                point++;
            } while (n > 0);
        }
        route_path_fill_scales(object->shape_25C, current->points_04, current->count_00);
    }
    return moved;
}
