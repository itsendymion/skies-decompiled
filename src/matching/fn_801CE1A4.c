typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct EffectDrawColouredStripEntry {
    u8 pad_00[8];
    f32 value_08;
    u8 pad_0C[4];
} EffectDrawColouredStripEntry;

extern f32 lbl_8034BD18;
extern f32 lbl_8034BD1C;
extern double lbl_8034BD20;
extern s32 deferred_arena_exists;
extern s32 deferred_sorting_on;
extern u32 deferred_arena_size;
extern s16 deferred_nodes_used;
extern u32 deferred_arena_used;
extern void *deferred_cursor;
extern s32 deferred_list_recorded;
extern u8 draw_alpha_threshold;
extern s32 reset_in_progress;

extern void draw_context_choose_layer_path(void);
extern void draw_context_reapply(void);
extern void deferred_register_list(s32 category, f32 value);
extern void fn_8024DE18(void);
extern void fn_8024DE74(void);
extern void primitive_coloured_strip_3d(void *buffer, s32 count, s32 mode);
extern void render_set_depth_test(s32 enabled, s32 mode, s32 update);
extern void material_set_draw_parameters(s32 a, u8 b, s32 c, s32 d, u8 e, s32 slot);
extern void material_set_pointer(void *value, s32 flag);
extern void display_list_open_recording(void *destination, u32 length, s32 mode);
extern void display_list_open_first_recording(void *destination, u32 length, s32 mode);
extern void display_list_note_drawn(s32 value);

void effect_draw_coloured_strip(EffectDrawColouredStripEntry *entries, s32 count, s32 mode, s32 flags) {
    f32 average;
    s32 i;

    if (count <= 0) {
        return;
    }
    if ((flags & 0x00800000) == 0) {
        average = lbl_8034BD18;
        for (i = 0; i < count; i++) {
            average += entries[i].value_08;
        }
        average /= (f32)count;
    } else {
        average = entries[0].value_08;
    }

    if (deferred_sorting_on != 0 && (flags & 0x00001000) != 0) {
        if (mode == 0) {
            if ((flags & 0x00000100) != 0) {
                void *destination;
                u32 length;

                if (deferred_nodes_used < 0x400) {
                    if (deferred_arena_size > deferred_arena_used &&
                        deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                        length = deferred_arena_size - deferred_arena_used;
                        destination = deferred_cursor;
                        if (reset_in_progress != 0) {
                            destination = (void *)0;
                        }
                        if (destination != 0) {
                            fn_8024DE18();
                            if (deferred_list_recorded == 0) {
                                display_list_open_first_recording(destination, deferred_arena_size, 2);
                                deferred_list_recorded = 1;
                            } else {
                                display_list_open_recording(destination, length, 2);
                            }
                            fn_8024DE74();
                        } else {
                            display_list_open_first_recording(destination, length, 2);
                        }
                        draw_context_choose_layer_path();
                    }
                }
                draw_context_reapply();
                primitive_coloured_strip_3d(entries, count, mode);
                display_list_note_drawn(1);
                if (deferred_nodes_used < 0x400 &&
                    deferred_arena_size > deferred_arena_used &&
                    deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                    deferred_register_list(0, lbl_8034BD1C + average);
                }
                display_list_note_drawn(0);
                return;
            } else {
                draw_context_reapply();
                primitive_coloured_strip_3d(entries, count, mode);
                return;
            }
        } else if ((flags & 0x00008000) != 0) {
            void *destination;
            u32 length;

            if (deferred_nodes_used < 0x400) {
                if (deferred_arena_size > deferred_arena_used &&
                    deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                    length = deferred_arena_size - deferred_arena_used;
                    destination = deferred_cursor;
                    if (reset_in_progress != 0) {
                        destination = (void *)0;
                    }
                    if (destination != 0) {
                        fn_8024DE18();
                        if (deferred_list_recorded == 0) {
                            display_list_open_first_recording(destination, deferred_arena_size, 3);
                            deferred_list_recorded = 1;
                        } else {
                            display_list_open_recording(destination, length, 3);
                        }
                        fn_8024DE74();
                    } else {
                        display_list_open_first_recording(destination, length, 3);
                    }
                    draw_context_choose_layer_path();
                }
            }
            material_set_pointer((void *)0, 1);
            material_set_draw_parameters(6, draw_alpha_threshold, 0, 6, draw_alpha_threshold, 1);
            draw_context_reapply();
            primitive_coloured_strip_3d(entries, count, mode);
            material_set_pointer((void *)0, 1);
            material_set_draw_parameters(4, 0, 0, 7, 0, 1);
            display_list_note_drawn(1);
            if (deferred_nodes_used < 0x400 &&
                deferred_arena_size > deferred_arena_used &&
                deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                deferred_register_list(1, lbl_8034BD1C + average);
            }
            display_list_note_drawn(0);
            return;
        } else {
            void *destination;
            u32 length;

            if (deferred_nodes_used < 0x400) {
                if (deferred_arena_size > deferred_arena_used &&
                    deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                    length = deferred_arena_size - deferred_arena_used;
                    destination = deferred_cursor;
                    if (reset_in_progress != 0) {
                        destination = (void *)0;
                    }
                    if (destination != 0) {
                        fn_8024DE18();
                        if (deferred_list_recorded == 0) {
                            display_list_open_first_recording(destination, deferred_arena_size, 3);
                            deferred_list_recorded = 1;
                        } else {
                            display_list_open_recording(destination, length, 3);
                        }
                        fn_8024DE74();
                    } else {
                        display_list_open_first_recording(destination, length, 3);
                    }
                    draw_context_choose_layer_path();
                }
            }
            if ((flags & 0x00004000) != 0) {
                render_set_depth_test(1, 3, 0);
            }
            draw_context_reapply();
            primitive_coloured_strip_3d(entries, count, mode);
            render_set_depth_test(1, 3, 1);
            display_list_note_drawn(1);
            if (deferred_nodes_used < 0x400 &&
                deferred_arena_size > deferred_arena_used &&
                deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                deferred_register_list(8, lbl_8034BD1C + average);
            }
            display_list_note_drawn(0);
            return;
        }
    }

    draw_context_reapply();
    primitive_coloured_strip_3d(entries, count, mode);
}
