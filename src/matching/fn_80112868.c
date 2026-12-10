typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ControllerState {
    u8 pad_00[0x14];
    s16 stick_x_14;
    s16 stick_y_16;
} ControllerState;

typedef struct RouteDescriptor {
    u8 pad_00[0x2C];
} RouteDescriptor;

typedef struct RouteVector {
    f32 x;
    f32 y;
    f32 z;
} RouteVector;

typedef struct RouteState {
    u8 pad_000[0x38];
    f32 position_x_038;
    f32 position_y_03C;
    f32 position_z_040;
    s32 rotation_x_044;
    s32 rotation_y_048;
    s32 rotation_z_04C;
    u8 pad_050[0xB4];
    RouteVector position_104;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    u8 pad_11C[0x54];
    u16 state_170;
    u16 state_172;
    u8 pad_174[0x1C];
    f32 field_190;
    u8 pad_194[4];
    s32 field_198;
    s32 field_19C;
    u8 pad_1A0[0x1C];
    RouteDescriptor *descriptor_1BC;
    u8 pad_1C0[0x2C];
    s8 sound_active_1EC;
    u8 pad_1ED[0x4F];
    s32 sound_handle_23C;
} RouteState;

extern ControllerState *pad_record_table[];
extern s8 move_sound_last_variant;
extern s8 move_sound_last_effect;
extern const f32 lbl_80349D40;
extern const f32 lbl_80349D44;
extern const f32 lbl_80349DD0;
extern const f32 lbl_80349DD4;

extern void player_object_draw_with_follower(RouteState *state);
extern void collision_list_follow_actor(RouteState *state, RouteDescriptor *descriptor);
extern void actor_note_selected_change(s32 event, RouteState *state);
extern s32 sound_effect_play(s32 first, s32 second, s32 third);
extern void sound_request_stop_by_id(s32 handle);

void player_rope_climb_step(RouteState *state) {
    s16 input;
    s32 replace_sound;
    s8 active;
    f32 elapsed;

    state->field_190 = lbl_80349D40;
    player_object_draw_with_follower(state);

    input = pad_record_table[0]->stick_y_16;
    if (input < -10) {
        replace_sound = 1;
        if (move_sound_last_effect == 5 && move_sound_last_variant == 0x1C) {
            replace_sound = 0;
        }
        active = state->sound_active_1EC;
        if (active != 1 || replace_sound != 0) {
            if (active == 1 && replace_sound != 0 && active == 1) {
                sound_request_stop_by_id(state->sound_handle_23C);
                state->sound_active_1EC = 0;
            }
            state->sound_handle_23C = sound_effect_play(0x0F, 5, 0x1C);
            move_sound_last_effect = 5;
            move_sound_last_variant = 0x1C;
            state->sound_active_1EC = 1;
        }
        actor_note_selected_change(0x1F, state);
        if (state->field_19C == 1) {
            input = pad_record_table[0]->stick_x_14;
            if (input > 0x20) {
                state->rotation_y_048 += 0x2D8;
                state->field_114 = state->rotation_y_048;
            } else if (input < -0x20) {
                state->rotation_y_048 -= 0x2D8;
                state->field_114 = state->rotation_y_048;
            }
            elapsed = lbl_80349D44;
            while (elapsed <= lbl_80349DD4) {
                state->position_y_03C += lbl_80349DD0;
                collision_list_follow_actor(state, state->descriptor_1BC);
                if (state->state_170 == 0x0E) {
                    break;
                }
                elapsed += lbl_80349DD0;
            }
        }
    } else if (input > 10) {
        replace_sound = 1;
        if (move_sound_last_effect == 5 && move_sound_last_variant == 0x1D) {
            replace_sound = 0;
        }
        active = state->sound_active_1EC;
        if (active != 1 || replace_sound != 0) {
            if (active == 1 && replace_sound != 0 && active == 1) {
                sound_request_stop_by_id(state->sound_handle_23C);
                state->sound_active_1EC = 0;
            }
            state->sound_handle_23C = sound_effect_play(0x0F, 5, 0x1D);
            move_sound_last_effect = 5;
            move_sound_last_variant = 0x1D;
            state->sound_active_1EC = 1;
        }
        actor_note_selected_change(0x20, state);
        if (state->field_19C == 1) {
            input = pad_record_table[0]->stick_x_14;
            if (input > 0x20) {
                state->rotation_y_048 += 0x2D8;
                state->field_114 = state->rotation_y_048;
            } else if (input < -0x20) {
                state->rotation_y_048 -= 0x2D8;
                state->field_114 = state->rotation_y_048;
            }
            elapsed = lbl_80349D44;
            while (elapsed <= lbl_80349D40) {
                state->position_y_03C -= lbl_80349DD0;
                collision_list_follow_actor(state, state->descriptor_1BC);
                if (state->state_170 == 0x0E) {
                    break;
                }
                elapsed += lbl_80349DD0;
            }
        }
    } else {
        if (state->sound_active_1EC == 1) {
            sound_request_stop_by_id(state->sound_handle_23C);
            state->sound_active_1EC = 0;
        }
        actor_note_selected_change(0x1E, state);
    }

    state->position_104.x = state->position_x_038;
    state->position_104.y = state->position_y_03C;
    state->position_104.z = state->position_z_040;
    state->field_110 = state->rotation_x_044;
    state->field_114 = state->rotation_y_048;
    state->field_118 = state->rotation_z_04C;
}
