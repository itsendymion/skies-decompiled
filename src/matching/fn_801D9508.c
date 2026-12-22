typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldBootstrapVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} FieldBootstrapVec4;

typedef struct FieldBootstrapRecord {
    u32 flags;
    FieldBootstrapVec4 source;
    FieldBootstrapVec4 target;
    FieldBootstrapVec4 input;
    FieldBootstrapVec4 current;
    u32 duration;
    u32 elapsed;
    s32 delay;
} FieldBootstrapRecord;

typedef struct FieldBootstrapControls {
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
    u8 mode_0C;
    u8 mode_0D;
    u8 mode_0E;
    u8 mode_0F;
    s16 selector_max;
    u16 selector_state;
} FieldBootstrapControls;

typedef struct FieldBootstrapState {
    FieldBootstrapControls controls;
    FieldBootstrapRecord primary;
    FieldBootstrapRecord records_a[3];
    FieldBootstrapRecord records_b[3];
} FieldBootstrapState;

extern FieldBootstrapState* title_menu_state;
extern u8 title_menu_sprite1[];
extern u8 title_menu_sprite2[];
extern u8 title_menu_sprite3[];
extern u8 title_menu_sprite4[];
extern f32 lbl_8034BE58;
extern f32 lbl_8034BE5C;
extern f32 lbl_8034BE64;

extern void stepped_values_advance_four(void*);
extern f32 title_submit_sprite(void*, s32, s32, f32, f32, f32, f32);

void title_menu_draw_entries(void) {
    s32 offset;
    s32 i;
    f32 cursor;
    FieldBootstrapState* state;

    stepped_values_advance_four((u8*)title_menu_state + 0x14);

    i = 0;
    offset = 0;
    while ((s16)i < 3) {
        stepped_values_advance_four((u8*)title_menu_state + offset + 0x64);
        stepped_values_advance_four((u8*)title_menu_state + offset + 0x154);
        offset += 0x50;
        i += 1;
    }

    state = title_menu_state;
    cursor = title_submit_sprite(
        title_menu_sprite1,
        0,
        0,
        lbl_8034BE64,
        lbl_8034BE58,
        state->records_b[0].current.x,
        state->records_a[0].current.x);

    state = title_menu_state;
    cursor = title_submit_sprite(
        title_menu_sprite4,
        0,
        0,
        cursor,
        lbl_8034BE58,
        state->records_b[1].current.x,
        state->records_a[1].current.x);

    state = title_menu_state;
    switch (state->controls.selector) {
    case 0:
        title_submit_sprite(
            title_menu_sprite2,
            0,
            0,
            cursor,
            lbl_8034BE58,
            lbl_8034BE5C,
            state->primary.current.x);
        break;
    case 1:
        title_submit_sprite(
            title_menu_sprite3,
            0,
            0,
            cursor,
            lbl_8034BE58,
            lbl_8034BE5C,
            state->primary.current.x);
        break;
    }
}
