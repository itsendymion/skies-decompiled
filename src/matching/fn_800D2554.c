typedef unsigned char u8;
typedef float f32;

typedef struct Fn800D2554State {
    u8 padding_00[0x1C];
    f32 first_1C;
    u8 padding_20[4];
    f32 second_24;
} Fn800D2554State;

extern Fn800D2554State fade_layer_current;
extern void fade_layer_range_tween_start(int mode, Fn800D2554State *state, f32 value1,
                        f32 state1, f32 value2, f32 state2);

void fade_layer_range_set(f32 value1, f32 value2) {
    fade_layer_range_tween_start(1, &fade_layer_current, value1, fade_layer_current.first_1C,
                value2, fade_layer_current.second_24);
}
