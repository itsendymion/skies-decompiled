typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern s8 party_route[];
extern s32 deferred_field_list_count;
extern f32 lbl_8034BD64;
extern f32 lbl_8034BD68;
extern f32 lbl_8034BD6C;
extern f32 lbl_8034BD70;
extern s32 draw_pass;
extern void *deferred_field_lists[];
extern f32 deferred_model_color[];

extern void cull_set_near_far(u32 value, f32 x, f32 y);
extern void *deferred_arena_cursor(void);
extern s32 deferred_arena_free_bytes(void);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void deferred_open_recording(void *arg0, s32 arg1, s32 arg2);
extern void shadow_volume_draw_tree(void *arg0);
extern s32 display_list_close_recording(void);
extern void render_matrix_pop(void);
extern void deferred_arena_advance(void *arg0);

void deferred_record_model(s32 arg0, f32 *vector) {
    void *list; /* display-list arena cursor the list is recorded into */
    s32 state;
    s32 success = 0;
    s32 route = *(s32 *)party_route;

    if (route == 0xEF && party_route[8] == 'a') {
        deferred_field_list_count = 0;
        return;
    }
    if (deferred_field_list_count >= 0x40) {
        return;
    }

    if (route >= 0x1F4 && route <= 0x257) {
        cull_set_near_far(1, lbl_8034BD64, lbl_8034BD68);
    } else if (route == 0xCC && party_route[8] == 'a') {
        cull_set_near_far(1, lbl_8034BD64, lbl_8034BD68);
    } else if (route == 0x0D && party_route[8] == 'b') {
        cull_set_near_far(1, lbl_8034BD64, lbl_8034BD6C);
    } else if (route == 0x0D && party_route[8] == 'e') {
        cull_set_near_far(1, lbl_8034BD64, lbl_8034BD6C);
    } else {
        cull_set_near_far(1, lbl_8034BD64, lbl_8034BD70);
    }

    list = deferred_arena_cursor();
    state = deferred_arena_free_bytes();
    if (list != 0 && state != 0) {
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        deferred_open_recording(list, state, 1);
        shadow_volume_draw_tree((void *)arg0);
        arg0 = display_list_close_recording();
        render_matrix_pop();
        draw_pass = 1;
        if (arg0 != 0) {
            success = 1;
        }
        if (success != 0) {
            deferred_field_lists[deferred_field_list_count] = list;
            deferred_arena_advance((void *)arg0);
            deferred_field_list_count += 1;
            deferred_model_color[0] = vector[0];
            deferred_model_color[1] = vector[1];
            deferred_model_color[2] = vector[2];
            deferred_model_color[3] = vector[3];
        }
    }

    cull_set_near_far(0, lbl_8034BD64, lbl_8034BD70);
}
