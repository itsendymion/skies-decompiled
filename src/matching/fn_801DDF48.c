typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    s16 x;
    s16 y;
    int entry;
} Point;

typedef struct {
    char pad[0x10];
    u32 width;
    u32 height;
} Dimensions;

typedef struct {
    char pad[0xC];
    Dimensions *dimensions;
} Image;

typedef struct {
    char pad[8];
    Image *image;
} Entry;

typedef struct {
    Entry *entries;
    int count;
} Resource;

extern const float lbl_8034BEF8; /* 256.0f */
extern void *arena_allocate_tracked(u32 size);

Point *texture_slot_sample_grid(u16 *count, Resource *resource, s16 step_x, s16 step_y) {
    Point *result;
    float pos;
    int total;
    Dimensions *dims;
    Entry *cell;
    int index;
    int cols;
    int k;
    int rows;
    int j;
    s16 row;
    Point *out;
    Entry *entry;
    Dimensions *dimensions;
    int x;
    int nx;
    int y;
    int ny;
    int i;
    int dx;
    int dy;
    int first_x;
    int first_y;

    first_x = step_x;
    first_x *= 2;
    dx = step_x;
    first_y = step_y;
    first_y *= 2;
    dy = step_y;
    *count = 0;

    entry = resource->entries;
    for (i = total = 0; i < resource->count; i++, entry++) {
        if (entry->image) {
            dimensions = entry->image->dimensions;
            nx = 1;
            for (x = first_x; x <= (int)dimensions->width; x += dx) {
                nx++;
            }
            ny = 1;
            for (y = first_y; y <= (int)dimensions->height; y += dy) {
                ny++;
            }
            total += ny * nx;
        }
    }
    if (total == 0) {
        return 0;
    }

    result = out = arena_allocate_tracked(total * sizeof(Point));
    if (!result) {
        return 0;
    }
    *count = total;

    cell = resource->entries;
    for (index = 0; index < resource->count; cell++, index++) {
        if (cell->image) {
            dims = cell->image->dimensions;
            cols = 1;
            for (x = first_x; x <= (int)dims->width; x += dx) {
                cols++;
            }
            rows = 1;
            for (y = first_y; y <= (int)dims->height; y += dy) {
                rows++;
            }
            for (j = 0; j < rows; j++) {
                pos = (float)step_y * (float)j;
                row = lbl_8034BEF8 * (pos / (float)dims->height);
                for (k = 0; k < cols; k++) {
                    out->y = row;
                    pos = (float)step_x * (float)k;
                    out->x = lbl_8034BEF8 * (pos / (float)dims->width);
                    out->entry = index;
                    out++;
                }
            }
        }
    }
    return result;
}
