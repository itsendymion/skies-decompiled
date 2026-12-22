typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct TitleMenuSetupVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} TitleMenuSetupVec4;

typedef struct TitleMenuSetupRecord {
    u32 flags;
    TitleMenuSetupVec4 source;
    TitleMenuSetupVec4 target;
    TitleMenuSetupVec4 input;
    TitleMenuSetupVec4 current;
    u32 duration;
    u32 elapsed;
    s32 delay;
} TitleMenuSetupRecord;

typedef struct TitleMenuSetupControls {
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
} TitleMenuSetupControls;

typedef struct TitleMenuSetupState {
    TitleMenuSetupControls controls;
    TitleMenuSetupRecord primary;
    TitleMenuSetupRecord records_a[3];
    TitleMenuSetupRecord records_b[3];
    u32 tick;
} TitleMenuSetupState;

extern TitleMenuSetupState *title_menu_state;
extern f32 title_menu_brightness[3];

extern void stepped_values_start_four(void *record, u32 duration, s32 delay,
                        f32 start_x, f32 start_y, f32 start_z, f32 start_w,
                        f32 end_x, f32 end_y, f32 end_z, f32 end_w);
extern void stepped_values_start_one(void *record, u32 duration, s32 delay, f32 start, f32 end);
extern s32 memory_card_service_channel(void);

void title_menu_setup(void) {
    s32 i;

    title_menu_state->controls.flags_00 = 0;
    title_menu_state->controls.selector = 0;
    title_menu_state->controls.ready_02 = 0;
    title_menu_state->controls.field_03 = 0;
    title_menu_state->controls.field_04 = 0;
    title_menu_state->controls.state = -1;
    title_menu_state->controls.field_0C = -1;
    title_menu_state->tick = 0;
    stepped_values_start_four(&title_menu_state->primary, 10, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);

    for (i = 0; i < 3; i++) {
        stepped_values_start_four(&title_menu_state->records_a[i], 10, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        stepped_values_start_four(&title_menu_state->records_b[i], 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        title_menu_brightness[i] = 1.0f;
    }

    if (memory_card_service_channel() == 1) {
        title_menu_state->controls.field_03 = 1;
        stepped_values_start_one(&title_menu_state->records_b[1], 1, 0, 1.0f, 1.0f);
        title_menu_brightness[1] = 1.0f;
        if (title_menu_state->controls.enabled[1] == 0) {
            title_menu_state->controls.selector = 1;
        }
        title_menu_state->controls.enabled[1] = 1;
    } else {
        title_menu_state->controls.field_03 = 0;
        title_menu_state->controls.enabled[1] = 0;
        stepped_values_start_one(&title_menu_state->records_b[1], 1, 0, 0.7f, 0.7f);
        title_menu_brightness[1] = 0.7f;
    }

    if (title_menu_state->controls.field_03 == 1) {
        title_menu_state->controls.selector = 1;
    }
    title_menu_state->controls.field_04 = 0;
    title_menu_state->controls.enabled[0] = 1;
    if (title_menu_state->controls.field_03 == 1) {
        title_menu_state->controls.enabled[1] = 1;
    } else {
        title_menu_state->controls.enabled[1] = 0;
        stepped_values_start_one(&title_menu_state->records_b[1], 1, 0, 0.7f, 0.7f);
        title_menu_brightness[1] = 0.7f;
    }
    if (title_menu_state->controls.field_04 == 1) {
        title_menu_state->controls.enabled[2] = 1;
    } else {
        title_menu_state->controls.enabled[2] = 0;
        stepped_values_start_one(&title_menu_state->records_b[2], 1, 0, 0.7f, 0.7f);
        title_menu_brightness[2] = 0.7f;
    }
    title_menu_state->controls.selector_max = 2;
}
