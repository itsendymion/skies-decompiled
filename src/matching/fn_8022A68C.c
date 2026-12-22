typedef signed int s32;
typedef unsigned int u32;

typedef struct TitleState0ResetSubsystemsState {
    char pad_00[0x0C];
    s32 field_0C;
} TitleState0ResetSubsystemsState;

extern float lbl_8034C688;
extern float lbl_8034C6A0;
extern float fog_near;
extern float fog_far;
extern s32 field_leave_to_title;
extern char camera_view[];
extern char title_boot_draw_context[];
extern TitleState0ResetSubsystemsState main_mode_states;

extern void draw_context_fill_defaults(s32 arg0, char* arg1);
extern void scene_light_set_defaults(void);
extern void boot_store_three_words(u32 red, u32 green, u32 blue);
extern void arena_free_all_list0_clone(void);
extern void text_reset_display_state(void);
extern void task_reset_with_layer_task(void);
extern void texture_cache_reset(s32 arg0);
extern void camera_reset_module(void);
extern void render_camera_set_defaults(char* arg0);
extern void view_set_near_far(float arg0, float arg1);

/* Mode-3 state 0: reset the task, resource, camera, motion and display
 * subsystems for the front end, set the near/far planes (-1, -65535) and
 * enter state 1 (title_state1_choose_screens). */
void title_state0_reset_subsystems(void) {
    TitleState0ResetSubsystemsState* state;

    arena_free_all_list0_clone();
    task_reset_with_layer_task();
    texture_cache_reset(0x400);
    camera_reset_module();
    scene_light_set_defaults();
    boot_store_three_words(0xFF000000, 0xFF000000, 0xFF000000);
    render_camera_set_defaults(camera_view);

    {
        float temp_f1 = lbl_8034C688;
        float temp_f2 = lbl_8034C6A0;
        fog_near = temp_f1;
        fog_far = temp_f2;
        view_set_near_far(temp_f1, temp_f2);
    }

    draw_context_fill_defaults(1, title_boot_draw_context);
    text_reset_display_state();

    if (field_leave_to_title == 1) {
        field_leave_to_title = 0;
    }

    state = &main_mode_states;
    state->field_0C = 1;
}
