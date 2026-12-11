typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct EncounterTransitionStepRouteState {
    unsigned char pad0[0x18];
    s32 state_18;
} EncounterTransitionStepRouteState;

typedef struct EncounterTransitionStepFlagRecord {
    unsigned char pad0[0x8];
    u32 flags_08;
} EncounterTransitionStepFlagRecord;

typedef struct EncounterTransitionStepExtentState {
    unsigned char pad0[0x18];
    f32 scale_18;
} EncounterTransitionStepExtentState;

extern s32 encounter_transition_state;
extern EncounterTransitionStepFlagRecord *encounter_transition_draw_context;
extern f32 lbl_80346C70;
extern s32 lbl_80346C6C;
extern s32 encounter_sound_load_phase;
extern char encounter_transition_camera[];
extern EncounterTransitionStepExtentState projection_state;
extern char default_texture_list;
extern char effect_template_object[];
extern EncounterTransitionStepRouteState main_mode_states;
extern f32 lbl_80348BD8;
extern f32 lbl_80348BDC;
extern f32 lbl_80348BE0;
extern f32 lbl_80348BE4;

extern void render_camera_set_defaults(void *arg0);
extern void draw_context_fill_defaults(s32 arg0, void *arg1);
extern void draw_context_push(void *arg0);
extern void camera_reset_view_from_eye(void *arg0);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 arg0);
extern void render_matrix_translate(s32 arg0, f32 arg1, f32 arg2, f32 arg3);
extern void render_matrix_scale(s32 arg0, f32 arg1, f32 arg2, f32 arg3);
extern void render_texture_select_list(void *arg0);
extern void chunk_cpu_draw_tree_effect(void *arg0);
extern void render_matrix_pop(void);
extern void draw_context_pop(s32 arg0);
extern s32 encounter_sound_loader(void);
extern s32 effect_transition_driver(void *arg0);

s32 encounter_transition_step(void *arg0) {
    switch (encounter_transition_state) {
    case 0:
    {
        f32 reset_float;

        render_camera_set_defaults(encounter_transition_camera);
        draw_context_fill_defaults(1, encounter_transition_draw_context);
        reset_float = lbl_80348BD8;
        encounter_transition_draw_context->flags_08 |= 0x100;
        lbl_80346C70 = reset_float;
        lbl_80346C6C = 0;
        encounter_transition_state = 1;
        encounter_sound_load_phase = 0;
    }
    case 1:
        draw_context_push(encounter_transition_draw_context);
        camera_reset_view_from_eye(encounter_transition_camera);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);
        render_matrix_translate(0, lbl_80348BDC, lbl_80348BDC,
                    lbl_80348BE0 * projection_state.scale_18);
        render_matrix_scale(0, lbl_80348BE4, lbl_80348BD8, lbl_80348BD8);
        render_texture_select_list(&default_texture_list);
        chunk_cpu_draw_tree_effect(effect_template_object);
        render_matrix_pop();
        draw_context_pop(0);
        encounter_transition_state = 2;
        break;
    case 2: {
        s32 ready;
        s32 result;
        s32 mode_ok;
        s32 route_mode;
        s32 check;

        result = 0;
        ready = 0;
        mode_ok = 0;
        route_mode = main_mode_states.state_18;
        if (route_mode == 0xC || route_mode == 0xD) {
            mode_ok = 1;
        }
        if (mode_ok != 0) {
            ready = 1;
        } else {
            ready = encounter_sound_loader();
        }
        check = effect_transition_driver(arg0);
        if (ready != 0 && check != 0) {
            result = 1;
        }
        return result;
    }
    }

    return 0;
}
