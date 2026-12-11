typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct WorldmapShipMenuTaskState {
    char pad_00[0x04];
    s32 field_04;
    f32 field_08;
} WorldmapShipMenuTaskState;

typedef struct WorldmapShipMenuTaskObj {
    char pad_00[0x14];
    s32 field_14;
    u8 flags_18;
    u8 state_19;
    char pad_1A[0x0A];
    WorldmapShipMenuTaskState *field_24;
} WorldmapShipMenuTaskObj;

extern s32 reset_in_progress;
extern s32 ship_menu_open_to_map;
extern s32 screen_fading;
extern s32 worldmap_screen_open;
extern s32 save_requested;
extern s32 field_menu_allowed;
extern s32 player_input_diverted;

extern f32 lbl_80349534;
extern f32 lbl_80349540;
extern f32 lbl_80349550;
extern f32 lbl_80349560;
extern f32 lbl_80349564;
extern f32 lbl_80349568;

extern void task_set_index_limit(s32 arg0);
extern void ship_menu_reset_for_mode(WorldmapShipMenuTaskState *arg0);
extern void sound_sequences_scale_master(s32 arg0);
extern void ship_menu_entries_animate(WorldmapShipMenuTaskState *arg0);
extern s32 ship_menu_navigate(WorldmapShipMenuTaskState *arg0);
extern void fade_start_to_black(f32 arg0);
extern void worldmap_screen_state_create(void);
extern void field_ship_bridge_script_start(void);
extern void ship_route_transition_request_fixed(void);
extern void fade_start_from_black(f32 arg0);
extern void sound_sequences_apply_levels(void);
extern void capture_draw_overlay(f32 arg0, f32 arg1);
extern void worldmap_ship_menu_draw(WorldmapShipMenuTaskState *arg0);
extern void camera_capture_target(void);

void worldmap_ship_menu_task(WorldmapShipMenuTaskObj *arg0) {
    WorldmapShipMenuTaskState *state;
    s32 do_camera;
    s32 do_draw;
    s32 result;

    do_camera = 1;
    do_draw = 1;
    state = arg0->field_24;

    if (reset_in_progress != 0) {
        arg0->state_19 = 9;
    }

    switch (arg0->state_19) {
    case 0:
    case 0xFE:
        task_set_index_limit(arg0->field_14);
        ship_menu_reset_for_mode(arg0->field_24);
        sound_sequences_scale_master(-0x1F);
        if (ship_menu_open_to_map != 0) {
            state->field_04 = 0;
            arg0->state_19 = 2;
            break;
        }
        arg0->state_19 = 1;
    case 1:
        ship_menu_entries_animate(state);
        result = ship_menu_navigate(state);
        if (result != 0) {
            s32 next_state = 2;
            if (result < 0) {
                next_state = 6;
            }
            arg0->state_19 = next_state;
        }
        break;
    case 2:
        fade_start_to_black(lbl_80349568);
        arg0->state_19 = 3;
        break;
    case 3:
        if (screen_fading == 0) {
            do_camera = 0;
            do_draw = 0;
            if (state->field_04 == 0) {
                worldmap_screen_state_create();
                arg0->state_19 = 4;
            } else if (state->field_04 == 1) {
                field_ship_bridge_script_start();
                arg0->state_19 = 9;
            } else {
                arg0->state_19 = 8;
                ship_route_transition_request_fixed();
            }
        }
        break;
    case 4:
        do_camera = 0;
        do_draw = 0;
        if (worldmap_screen_open == 0) {
            fade_start_from_black(lbl_80349568);
            state->field_08 = lbl_80349560;
            arg0->state_19 = 5;
        }
        break;
    case 5:
        do_draw = 0;
        if (screen_fading == 0) {
            arg0->state_19 = 9;
        }
        break;
    case 6:
        arg0->state_19 = 7;
    case 7: {
        f32 limit = 0.0f;
        f32 value = state->field_08;
        state->field_08 = value - lbl_80349550;
        if (limit >= state->field_08) {
            arg0->state_19 = 9;
        }
        break;
    }
    case 8:
        if (save_requested != 0) {
            do_draw = 0;
            do_camera = 0;
            break;
        }
    default:
        task_set_index_limit(0x7FFFFFFF);
        field_menu_allowed = 1;
        player_input_diverted = 0;
        sound_sequences_apply_levels();
        arg0->flags_18 |= 0x40;
        return;
    }

    if (do_camera != 0) {
        capture_draw_overlay(lbl_80349564, lbl_80349540 * (lbl_80349534 - state->field_08) + lbl_80349540);
    }
    if (do_draw != 0) {
        worldmap_ship_menu_draw(state);
    }
    camera_capture_target();
}
