typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct SceneRenderLayeredPassVec {
    f32 x;
    f32 y;
    f32 z;
} SceneRenderLayeredPassVec;

typedef struct SceneRenderLayeredPassMap {
    s32 id_00;
    u8 pad_04[4];
    s8 letter_08;
} SceneRenderLayeredPassMap;

extern f32 lbl_8034BD18;
extern f32 lbl_8034BD1C;
extern f32 lbl_8034BD2C;
extern f32 lbl_8034BD30;
extern f32 lbl_8034BD34;
extern f32 lbl_8034BD38;
extern f32 lbl_8034BD3C;
extern f32 view_frustum[];
extern SceneRenderLayeredPassMap party_route;
extern s32 deferred_arena_exists;
extern s32 deferred_sorting_on;
extern s32 deferred_depth_key_mode;
extern u32 deferred_arena_size;
extern s32 deferred_list_recorded;
extern u32 staged_command;
extern u8 *staged_chunk_model;
extern u8 *staged_object_tree;
extern u32 staged_motion;
extern u32 staged_shape_motion;
extern u32 staged_motion_link;
extern u32 staged_link_shape_motion;
extern f32 staged_scalar;
extern u32 staged_render_flags;
extern s32 scene_far_plane_override;
extern s16 deferred_nodes_used;
extern u32 deferred_arena_used;
extern void *deferred_cursor;
extern s32 main_mode;
extern s32 reset_in_progress;
extern s32 draw_pass;
extern u8 draw_alpha_threshold;

extern u32 render_flags_for_request(u32 flags);
extern void scene_set_area_exceptions(void);
extern void render_command_draw_staged(void);
extern void deferred_register_list(s32 category, f32 value);
extern void draw_context_choose_layer_path(void);
extern void fn_8024DE18(void);
extern void fn_8024DE74(void);
extern void render_set_depth_test(s32 enabled, s32 mode, s32 update);
extern void material_set_draw_parameters(s32 a, u8 b, s32 c, s32 d, u8 e, s32 slot);
extern void material_set_pointer(void *value, s32 flag);
extern void material_set_uses_default_texture(s32 value);
extern void display_list_close_recording(void);
extern void display_list_open_recording(void *destination, u32 length, s32 mode);
extern void display_list_open_first_recording(void *destination, u32 length, s32 mode);
extern void render_matrix_transform_point(void *matrix, void *input, SceneRenderLayeredPassVec *output);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_pop(void);
extern void view_set_near_far(f32 first, f32 second);

/* Opens a GX display-list recording at `destination` (display_list_open_first_recording on the
   first recording after an arena reset, display_list_open_recording afterwards). */
static inline void fn_801CF248_begin_list(void *destination, u32 length, s32 mode)
{
    if (reset_in_progress != 0) {
        destination = (void *)0;
    }
    if (destination != 0) {
        fn_8024DE18();
        if (deferred_list_recorded == 0) {
            display_list_open_first_recording(destination, deferred_arena_size, mode);
            deferred_list_recorded = 1;
        } else {
            display_list_open_recording(destination, length, mode);
        }
        fn_8024DE74();
    } else {
        display_list_open_first_recording(destination, length, mode);
    }
}

/* Computes the depth-sort key for `category` from the object's view-space
   squared distance (or a fixed key for sort modes 1/2) and passes it to
   deferred_register_list. */
static inline void fn_801CF248_object_depth_key(u8 *object, s32 category)
{
    if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used && deferred_arena_exists != 0 && deferred_sorting_on != 0) {
        f32 key;
        SceneRenderLayeredPassVec position;

        if (deferred_depth_key_mode == 1) {
            key = 1410055424.0f;
        } else if (deferred_depth_key_mode == 2) {
            key = lbl_8034BD2C;
        } else {
            render_matrix_transform_point(0, object + 8, &position);
            key = position.x * position.x + position.y * position.y + position.z * position.z;
            if (key > 1410055424.0f) {
                key = 1410055424.0f;
            }
        }
        deferred_register_list(category, lbl_8034BD1C + key);
    }
}

static inline void fn_801CF248_depth_key(s32 category)
{
    if ((staged_command & 0xF) != 0) {
        fn_801CF248_object_depth_key(staged_chunk_model, category);
    } else {
        fn_801CF248_object_depth_key(staged_object_tree, category);
    }
}

void scene_render_layered_pass(void)
{
    u32 flags;
    s32 high;
    s32 pending;

    flags = render_flags_for_request(staged_render_flags);
    scene_set_area_exceptions();
    if ((flags & 0xFF000000) != 0) {
        if ((flags & 0x2000000) == 0) {
            if ((flags & 0x8000000) != 0) {
                if ((flags & 0x200000) == 0) {
                    if (deferred_nodes_used < 0x400) {
                        if (deferred_arena_size > deferred_arena_used && deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                            s32 special;

                            special = main_mode == 6 && party_route.id_00 == 0x74 && party_route.letter_08 == 'a' ? 1 : 0;
                            if (special) {
                                fn_801CF248_begin_list(deferred_cursor, deferred_arena_size - deferred_arena_used, 6);
                            } else {
                                fn_801CF248_begin_list(deferred_cursor, deferred_arena_size - deferred_arena_used, 4);
                            }
                            draw_context_choose_layer_path();
                        }
                    }
                    {
                        s32 muted;

                        muted = flags & 0x4000;
                        if (muted) {
                            render_set_depth_test(1, 3, 0);
                        }
                        render_command_draw_staged();
                        if (muted) {
                            render_set_depth_test(1, 3, 1);
                        }
                    }
                    fn_801CF248_depth_key(5);
                }
                fn_801CF248_begin_list(0, 0, 2);
                if ((staged_render_flags & 0x100000) != 0) {
                    render_matrix_push();
                    light_bank1_to_view_space();
                    light_bank2_to_view_space();
                    render_matrix_scale(0, lbl_8034BD30, lbl_8034BD30, lbl_8034BD30);
                }
                render_command_draw_staged();
                if ((staged_render_flags & 0x100000) != 0) {
                    render_matrix_pop();
                }
                display_list_close_recording();
                draw_pass = 1;
            } else if ((flags & 0x8000) != 0) {
                material_set_pointer(0, 1);
                material_set_draw_parameters(6, draw_alpha_threshold, 0, 6, draw_alpha_threshold, 1);
                render_command_draw_staged();
                material_set_pointer(0, 1);
                material_set_draw_parameters(4, 0, 0, 7, 0, 1);
            } else {
                high = flags & 0xFE000000;
                if (high != 0) {
                    if ((flags & 0x200000) == 0) {
                        if (deferred_nodes_used < 0x400) {
                            if (deferred_arena_size > deferred_arena_used && deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                                s32 special;

                                special = main_mode == 6 && party_route.id_00 == 0x74 && party_route.letter_08 == 'a' ? 1 : 0;
                                if (special) {
                                    fn_801CF248_begin_list(deferred_cursor, deferred_arena_size - deferred_arena_used, 6);
                                } else {
                                    fn_801CF248_begin_list(deferred_cursor, deferred_arena_size - deferred_arena_used, 4);
                                }
                                draw_context_choose_layer_path();
                            }
                        }
                        {
                            s32 muted;

                            muted = flags & 0x4000;
                            if (muted) {
                                render_set_depth_test(1, 3, 0);
                            }
                            render_command_draw_staged();
                            if (muted) {
                                render_set_depth_test(1, 3, 1);
                            }
                        }
                        switch (high) {
                        case 0x10000000:
                        default:
                            high = 3;
                            break;
                        case 0x20000000:
                            high = 4;
                            break;
                        case 0x40000000:
                            high = 6;
                            break;
                        case 0x80000000:
                            high = 7;
                            break;
                        case 0x4000000:
                            high = 8;
                            break;
                        }
                        fn_801CF248_depth_key(high);
                    }
                    fn_801CF248_begin_list(0, 0, 2);
                    if ((staged_render_flags & 0x100000) != 0) {
                        render_matrix_push();
                        light_bank1_to_view_space();
                        light_bank2_to_view_space();
                        render_matrix_scale(0, lbl_8034BD30, lbl_8034BD30, lbl_8034BD30);
                    }
                    render_command_draw_staged();
                    if ((staged_render_flags & 0x100000) != 0) {
                        render_matrix_pop();
                    }
                    display_list_close_recording();
                    draw_pass = 1;
                } else if ((flags & 0x1000000) != 0) {
                    {
                        s32 muted;

                        muted = flags & 0x4000;
                        if (muted) {
                            render_set_depth_test(1, 3, 0);
                        }
                        render_command_draw_staged();
                        if (muted) {
                            render_set_depth_test(1, 3, 1);
                        }
                    }
                } else {
                    render_command_draw_staged();
                }
            }
        }
    } else if (deferred_depth_key_mode != 0) {
        if (deferred_nodes_used < 0x400) {
            if (deferred_arena_size > deferred_arena_used && deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                fn_801CF248_begin_list(deferred_cursor, deferred_arena_size - deferred_arena_used, 1);
                draw_context_choose_layer_path();
            }
        }
        render_command_draw_staged();
        if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used && deferred_arena_exists != 0 && deferred_sorting_on != 0) {
            f32 key;

            key = lbl_8034BD18;
            switch (deferred_depth_key_mode) {
            case 1:
                key = 1410055424.0f;
                break;
            case 2:
                key = lbl_8034BD1C;
                break;
            }
            deferred_register_list(2, lbl_8034BD1C + key);
        }
    } else {
        if ((flags & 0x8000) != 0) {
            material_set_pointer(0, 1);
            material_set_draw_parameters(6, draw_alpha_threshold, 0, 6, draw_alpha_threshold, 1);
            render_command_draw_staged();
            material_set_pointer(0, 1);
            material_set_draw_parameters(4, 0, 0, 7, 0, 1);
        } else {
            if (deferred_sorting_on != 0 && (flags & 0x1000) != 0) {
                if ((flags & 0x200000) == 0) {
                    if (deferred_nodes_used < 0x400) {
                        if (deferred_arena_size > deferred_arena_used && deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                            s32 special;

                            special = main_mode == 6 && party_route.id_00 == 0x74 && party_route.letter_08 == 'a' ? 1 : 0;
                            if (special) {
                                fn_801CF248_begin_list(deferred_cursor, deferred_arena_size - deferred_arena_used, 6);
                            } else {
                                fn_801CF248_begin_list(deferred_cursor, deferred_arena_size - deferred_arena_used, 4);
                            }
                            draw_context_choose_layer_path();
                        }
                    }
                    {
                        s32 muted;

                        muted = flags & 0x4000;
                        if (muted) {
                            render_set_depth_test(1, 3, 0);
                        }
                        render_command_draw_staged();
                        if (muted) {
                            render_set_depth_test(1, 3, 1);
                        }
                    }
                    if ((flags & 0x800) != 0) {
                        fn_801CF248_depth_key(9);
                    } else if ((flags & 0x80) != 0) {
                        fn_801CF248_depth_key(3);
                    } else {
                        fn_801CF248_depth_key(2);
                    }
                }
                if ((flags & 0x200) == 0) {
                    if ((flags & 0x100) != 0) {
                        if (deferred_nodes_used < 0x400) {
                            if (deferred_arena_size > deferred_arena_used && deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                                fn_801CF248_begin_list(deferred_cursor, deferred_arena_size - deferred_arena_used, 2);
                                draw_context_choose_layer_path();
                            }
                        }
                        render_command_draw_staged();
                        fn_801CF248_depth_key(0);
                    } else {
                        fn_801CF248_begin_list(0, 0, 2);
                        render_command_draw_staged();
                        display_list_close_recording();
                        draw_pass = 1;
                    }
                }
            } else {
                if (party_route.id_00 == 0x217 && (flags & 0x4000) != 0) {
                    render_set_depth_test(1, 3, 0);
                }
                render_command_draw_staged();
                if (party_route.id_00 == 0x217 && (flags & 0x4000) != 0) {
                    render_set_depth_test(1, 3, 1);
                }
            }
        }
    }
    if ((flags & 0x2000) != 0) {
        material_set_uses_default_texture(0);
    }
    pending = scene_far_plane_override;
    staged_command = 0;
    staged_chunk_model = 0;
    staged_object_tree = 0;
    staged_motion = 0;
    staged_shape_motion = 0;
    staged_motion_link = 0;
    staged_link_shape_motion = 0;
    staged_scalar = lbl_8034BD18;
    staged_render_flags = 0;
    switch (pending) {
    case 2:
        view_frustum[0] = lbl_8034BD34;
        break;
    case 3:
        view_set_near_far(lbl_8034BD38, lbl_8034BD3C);
        break;
    case 1:
        view_set_near_far(lbl_8034BD38, lbl_8034BD3C);
        break;
    }
    scene_far_plane_override = 0;
    if (party_route.id_00 == 0x11 && party_route.letter_08 == 'a') {
        draw_alpha_threshold = 0x80;
    }
}
