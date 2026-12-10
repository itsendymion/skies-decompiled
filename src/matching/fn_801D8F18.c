typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801D8F18Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Fn801D8F18Vec4;

typedef struct Fn801D8F18Record {
    u32 flags;
    Fn801D8F18Vec4 source;
    Fn801D8F18Vec4 target;
    Fn801D8F18Vec4 input;
    Fn801D8F18Vec4 current;
    u32 duration;
    u32 elapsed;
    s32 delay;
} Fn801D8F18Record;

typedef struct Fn801D8F18Controls {
    u8 flags_00;
    s8 selector;
    u8 ready_02;
    s8 field_03;
    s8 field_04;
    s8 state;
    s8 enabled[3];
    u8 mode_09;
    u8 mode_0A;
    u8 mode_0B;
    s32 field_0C;
    s16 selector_max;
    u16 selector_state;
} Fn801D8F18Controls;

typedef struct Fn801D8F18State {
    Fn801D8F18Controls controls;
    Fn801D8F18Record primary;
    Fn801D8F18Record records_a[3];
    Fn801D8F18Record records_b[3];
    u32 tick;
} Fn801D8F18State;

extern Fn801D8F18State *lbl_8034765C;
extern f32 lbl_80311DF0[3];

extern void stepped_values_start_four(void *record, u32 duration, s32 delay,
                        f32 start_x, f32 start_y, f32 start_z, f32 start_w,
                        f32 end_x, f32 end_y, f32 end_z, f32 end_w);
extern void stepped_values_start_one(void *record, u32 duration, s32 delay, f32 start, f32 end);
extern s32 memory_card_service_channel(void);

void title_menu_setup(void) {
    s32 i;

    lbl_8034765C->controls.flags_00 = 0;
    lbl_8034765C->controls.selector = 0;
    lbl_8034765C->controls.ready_02 = 0;
    lbl_8034765C->controls.field_03 = 0;
    lbl_8034765C->controls.field_04 = 0;
    lbl_8034765C->controls.state = -1;
    lbl_8034765C->controls.field_0C = -1;
    lbl_8034765C->tick = 0;
    stepped_values_start_four(&lbl_8034765C->primary, 10, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);

    for (i = 0; i < 3; i++) {
        stepped_values_start_four(&lbl_8034765C->records_a[i], 10, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        stepped_values_start_four(&lbl_8034765C->records_b[i], 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        lbl_80311DF0[i] = 1.0f;
    }

    if (memory_card_service_channel() == 1) {
        lbl_8034765C->controls.field_03 = 1;
        stepped_values_start_one(&lbl_8034765C->records_b[1], 1, 0, 1.0f, 1.0f);
        lbl_80311DF0[1] = 1.0f;
        if (lbl_8034765C->controls.enabled[1] == 0) {
            lbl_8034765C->controls.selector = 1;
        }
        lbl_8034765C->controls.enabled[1] = 1;
    } else {
        lbl_8034765C->controls.field_03 = 0;
        lbl_8034765C->controls.enabled[1] = 0;
        stepped_values_start_one(&lbl_8034765C->records_b[1], 1, 0, 0.7f, 0.7f);
        lbl_80311DF0[1] = 0.7f;
    }

    if (lbl_8034765C->controls.field_03 == 1) {
        lbl_8034765C->controls.selector = 1;
    }
    lbl_8034765C->controls.field_04 = 0;
    lbl_8034765C->controls.enabled[0] = 1;
    if (lbl_8034765C->controls.field_03 == 1) {
        lbl_8034765C->controls.enabled[1] = 1;
    } else {
        lbl_8034765C->controls.enabled[1] = 0;
        stepped_values_start_one(&lbl_8034765C->records_b[1], 1, 0, 0.7f, 0.7f);
        lbl_80311DF0[1] = 0.7f;
    }
    if (lbl_8034765C->controls.field_04 == 1) {
        lbl_8034765C->controls.enabled[2] = 1;
    } else {
        lbl_8034765C->controls.enabled[2] = 0;
        stepped_values_start_one(&lbl_8034765C->records_b[2], 1, 0, 0.7f, 0.7f);
        lbl_80311DF0[2] = 0.7f;
    }
    lbl_8034765C->controls.selector_max = 2;
}
