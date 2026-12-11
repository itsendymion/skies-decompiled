typedef float f32;

typedef struct SimpleLight2SetColourState {
    unsigned char pad00[0xC];
    f32 neg_x;
    f32 value_y;
    unsigned char pad14[0x4];
    f32 x;
    f32 y;
    f32 z;
} SimpleLight2SetColourState;

extern SimpleLight2SetColourState simple_light2_drawer;

void simple_light2_set_colour(f32 x, f32 y, f32 z) {
    simple_light2_drawer.x = x;
    simple_light2_drawer.y = y;
    simple_light2_drawer.z = z;
}

void simple_light2_set_gains(f32 x, f32 y) {
    simple_light2_drawer.neg_x = -x;
    simple_light2_drawer.value_y = y;
}
