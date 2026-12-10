typedef unsigned int u32;
typedef float f32;

typedef struct Fn800E28D4Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn800E28D4Vector;

typedef struct Fn800E28D4Components {
    u32 upper;
    u32 middle;
    u32 masked;
} Fn800E28D4Components;

extern f32 minimap_destination[];
extern u32 minimap_destination_colour;
extern u32 minimap_dirty;

void minimap_destination_set(const Fn800E28D4Vector *vector,
                 const Fn800E28D4Components *components) {
    u32 packed;

    minimap_destination[0] = vector->x;
    minimap_destination[1] = vector->y;
    minimap_destination[2] = vector->z;

    packed = 0xFF000000 |
             ((components->upper & 0xFF) << 16) |
             ((components->middle & 0xFF) << 8) |
             (components->masked & 0x00FF0000);
    minimap_dirty = 1;
    minimap_destination_colour = packed;
}
