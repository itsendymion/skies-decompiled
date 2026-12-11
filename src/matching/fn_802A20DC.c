typedef float f32;

typedef struct SimpleLight1SetColourState {
    unsigned char pad00[0xC];
    f32 neg_x;
    f32 value_y;
    unsigned char pad14[0x4];
    f32 x;
    f32 y;
    f32 z;
} SimpleLight1SetColourState;

extern SimpleLight1SetColourState simple_light1_drawer;

void simple_light1_set_colour(f32 x, f32 y, f32 z) {
    simple_light1_drawer.x = x;
    simple_light1_drawer.y = y;
    simple_light1_drawer.z = z;
}

void simple_light1_set_gains(f32 x, f32 y) {
    simple_light1_drawer.neg_x = -x;
    simple_light1_drawer.value_y = y;
}
