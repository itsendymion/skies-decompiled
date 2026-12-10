typedef float f32;

extern const f32 lbl_803489B8;
extern const f32 lbl_803489BC;
extern const f32 lbl_803489C0;
extern const f32 lbl_803489C4;

void simple_light2_set_direction(f32 x, f32 y, f32 z);
void simple_light2_set_gains(f32 x, f32 y);
void simple_light2_set_colour(f32 x, f32 y, f32 z);
void simple_light1_set_direction(f32 x, f32 y, f32 z);
void simple_light1_set_gains(f32 x, f32 y);
void simple_light1_set_colour(f32 x, f32 y, f32 z);

void battle_float_states_init(void) {
    simple_light2_set_direction(lbl_803489B8, lbl_803489B8, lbl_803489BC);
    simple_light2_set_gains(lbl_803489C0, lbl_803489C4);
    simple_light2_set_colour(lbl_803489BC, lbl_803489BC, lbl_803489BC);
    simple_light1_set_direction(lbl_803489B8, lbl_803489B8, lbl_803489BC);
    simple_light1_set_gains(lbl_803489B8, lbl_803489B8);
    simple_light1_set_colour(lbl_803489B8, lbl_803489B8, lbl_803489B8);
}
