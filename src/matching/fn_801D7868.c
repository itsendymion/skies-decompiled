typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct MarkerPoint {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} MarkerPoint;

typedef struct MarkerRecord {
    s32 kind;
    f32 depth;
    s32 active;
    u32 color;
    MarkerPoint first;
    MarkerPoint second;
} MarkerRecord;

extern const f32 lbl_8034BE10;

void sprite_fill_line(
    MarkerRecord* record,
    u32 color,
    f32 depth,
    f32 first_x,
    f32 second_x,
    f32 first_y,
    f32 second_y,
    f32 first_z,
    f32 second_z
) {
    f32 zero;

    record->kind = 3;
    zero = lbl_8034BE10;
    record->depth = depth;
    record->active = 1;
    record->color = color;
    record->first.x = first_x;
    record->second.x = second_x;
    record->first.y = first_y;
    record->second.y = second_y;
    record->first.z = first_z;
    record->second.z = second_z;
    record->first.w = zero;
    record->second.w = zero;
}
