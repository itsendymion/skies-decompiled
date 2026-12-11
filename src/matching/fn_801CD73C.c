typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct EffectDrawDepthColouredStripVertex {
    char pad_00[8];
    float field_08;
    char pad_0C[4];
} EffectDrawDepthColouredStripVertex;

extern float lbl_8034BD18;
extern float lbl_8034BD1C;
extern s32 deferred_arena_exists;
extern s32 deferred_sorting_on;
extern u32 deferred_arena_size;
extern s32 deferred_list_recorded;
extern u32 deferred_arena_used;
extern void *deferred_cursor;
extern s16 deferred_nodes_used;
extern u8 draw_alpha_threshold;
extern s32 reset_in_progress;

extern void draw_context_choose_layer_path(void);
extern void draw_context_reapply(void);
extern void deferred_register_list(s32 category, float value);
extern void fn_8024DE18(void);
extern void fn_8024DE74(void);
extern void render_set_depth_test(s32 arg0, s32 arg1, s32 arg2);
extern void primitive_coloured_strip_2d(void *vertices, s32 count, s32 resource);
extern void material_set_pointer(s32 arg0, s32 arg1);
extern void material_set_draw_parameters(s32 arg0, u8 arg1, s32 arg2, s32 arg3, u8 arg4, s32 slot);
extern void display_list_open_recording(void *destination, u32 length, s32 mode);
extern void display_list_open_first_recording(void *destination, u32 source_or_length, s32 mode);
extern void display_list_note_drawn(s32 arg0);

#define FLUSH_BUFFER(mode)                                                     \
    do {                                                                       \
        if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used &&            \
            deferred_arena_exists != 0 && deferred_sorting_on != 0) {                         \
            void *buffer;                                                     \
            u32 amount;                                                        \
            amount = deferred_arena_size - deferred_arena_used;                             \
            buffer = deferred_cursor;                                             \
            if (reset_in_progress != 0) {                                           \
                buffer = 0;                                                    \
            }                                                                  \
            if (buffer != 0) {                                                 \
                fn_8024DE18();                                                 \
                if (deferred_list_recorded == 0) {                                       \
                    display_list_open_first_recording(buffer, deferred_arena_size, mode);                   \
                    deferred_list_recorded = 1;                                          \
                } else {                                                       \
                    display_list_open_recording(buffer, amount, mode);                         \
                }                                                              \
                fn_8024DE74();                                                 \
            } else {                                                           \
                display_list_open_first_recording(buffer, amount, mode);                             \
            }                                                                  \
            draw_context_choose_layer_path();                                                     \
        }                                                                      \
    } while (0)

void effect_draw_depth_coloured_strip(EffectDrawDepthColouredStripVertex *vertices, s32 count, s32 resource, u32 flags) {
    s32 i;
    float average;

    if (count <= 0) {
        return;
    }

    if ((flags & 0x00800000) == 0) {
        i = 0;
        average = lbl_8034BD18;
        for (; i < count; i++) {
            average += vertices[i].field_08;
        }
        average /= count;
    } else {
        average = vertices->field_08;
    }

    if (deferred_sorting_on != 0 && (flags & 0x1000) != 0) {
        if (resource == 0) {
            if ((flags & 0x100) != 0) {
                FLUSH_BUFFER(2);

                draw_context_reapply();
                primitive_coloured_strip_2d(vertices, count, resource);
                display_list_note_drawn(1);

                if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used &&
                    deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                    deferred_register_list(0, lbl_8034BD1C + average);
                }
                display_list_note_drawn(0);
            } else {
                draw_context_reapply();
                primitive_coloured_strip_2d(vertices, count, resource);
            }
        } else if ((flags & 0x8000) != 0) {
            FLUSH_BUFFER(3);

            material_set_pointer(0, 1);
            material_set_draw_parameters(6, draw_alpha_threshold, 0, 6, draw_alpha_threshold, 1);
            draw_context_reapply();
            primitive_coloured_strip_2d(vertices, count, resource);
            material_set_pointer(0, 1);
            material_set_draw_parameters(4, 0, 0, 7, 0, 1);
            display_list_note_drawn(1);

            if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used &&
                deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                deferred_register_list(1, lbl_8034BD1C + average);
            }
            display_list_note_drawn(0);
        } else {
            FLUSH_BUFFER(3);

            if ((flags & 0x4000) != 0) {
                render_set_depth_test(1, 3, 0);
            }
            draw_context_reapply();
            primitive_coloured_strip_2d(vertices, count, resource);
            render_set_depth_test(1, 3, 1);
            display_list_note_drawn(1);

            if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used &&
                deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                deferred_register_list(8, lbl_8034BD1C + average);
            }
            display_list_note_drawn(0);
        }
    } else {
        draw_context_reapply();
        primitive_coloured_strip_2d(vertices, count, resource);
    }
}
