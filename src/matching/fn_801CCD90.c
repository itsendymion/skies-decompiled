typedef signed short s16;
typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct EffectDrawPolygon2dTexture {
    char pad_00[4];
    u32 count_04;
} EffectDrawPolygon2dTexture;

extern s32 party_route[];
extern s32 deferred_arena_exists;
extern s32 deferred_sorting_on;
extern u32 deferred_arena_size;
extern s32 deferred_list_recorded;
extern u32 deferred_arena_used;
extern void *deferred_cursor;
extern s16 deferred_nodes_used;
extern s32 main_mode;
extern s32 reset_in_progress;
extern f32 lbl_8034BD1C;

extern void sprite_draw_polygon(void *input, s32 count, s32 has_texture, f32 value);
extern void draw_context_choose_layer_path(void);
extern void draw_context_reapply(void);
extern void deferred_register_list(s32 arg0, f32 arg1);
extern void fn_8024DE18(void);
extern void fn_8024DE74(void);
extern void render_set_depth_test(s32 arg0, s32 arg1, s32 arg2);
extern void render_texture_bind_current_list(s16 index);
extern void render_texture_select_list(EffectDrawPolygon2dTexture *texture);
extern void material_set_uses_default_texture(s32 value);
extern void display_list_open_recording(void *buffer, u32 amount, s32 mode);
extern void display_list_open_first_recording(void *buffer, u32 amount, s32 mode);
extern void display_list_note_drawn(s32 value);

#define FLUSH_BUFFER(mode)                                                     \
    do {                                                                       \
        void *buffer;                                                          \
        u32 amount;                                                            \
        amount = deferred_arena_size - deferred_arena_used;                                 \
        buffer = deferred_cursor;                                                 \
        if (reset_in_progress != 0) {                                               \
            buffer = 0;                                                        \
        }                                                                      \
        if (buffer != 0) {                                                     \
            fn_8024DE18();                                                     \
            if (deferred_list_recorded == 0) {                                           \
                display_list_open_first_recording(buffer, deferred_arena_size, mode);                       \
                deferred_list_recorded = 1;                                              \
            } else {                                                           \
                display_list_open_recording(buffer, amount, mode);                             \
            }                                                                  \
            fn_8024DE74();                                                     \
        } else {                                                               \
            display_list_open_first_recording(buffer, amount, mode);                                 \
        }                                                                      \
    } while (0)

void effect_draw_polygon_2d(void *input, s32 count, s32 has_texture,
                 EffectDrawPolygon2dTexture *texture, s16 texture_index,
                 s32 flags, f32 value) {
    f32 depth;

    if (count <= 0) {
        return;
    }
    depth = value;

    if ((flags & 0x2000) != 0) {
        material_set_uses_default_texture(1);
    }

    if (deferred_sorting_on != 0 && (flags & 0x1000) != 0) {
        if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used &&
            deferred_arena_exists != 0 && deferred_sorting_on != 0) {
            s32 is_ta = main_mode == 6 && party_route[0] == 0x74 &&
                        ((s8 *)party_route)[8] == 'a';
            if (is_ta != 0) {
                FLUSH_BUFFER(6);
            } else {
                FLUSH_BUFFER(4);
            }
            draw_context_choose_layer_path();
        }

        if ((flags & 0x4000) != 0) {
            render_set_depth_test(1, 3, 0);
        }
        draw_context_reapply();
        if (has_texture == 1) {
            if (texture != 0) {
                render_texture_select_list(texture);
                if (texture->count_04 <= (u32)(u16)texture_index) {
                    texture_index = (s16)(texture->count_04 - 1);
                }
            }
            render_texture_bind_current_list(texture_index);
        }
        sprite_draw_polygon(input, count, has_texture, value);
        render_set_depth_test(1, 3, 1);
        display_list_note_drawn(1);

        if (party_route[0] >= 0x1F4 && party_route[0] <= 0x257) {
            if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used &&
                deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                deferred_register_list(8, lbl_8034BD1C + depth);
            }
        } else {
            if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used &&
                deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                deferred_register_list(7, lbl_8034BD1C + depth);
            }
        }
        display_list_note_drawn(0);
    } else {
        if ((flags & 0x4000) != 0) {
            render_set_depth_test(1, 3, 0);
        }
        draw_context_reapply();
        if (has_texture == 1) {
            if (texture != 0) {
                render_texture_select_list(texture);
                if (texture->count_04 <= (u32)(u16)texture_index) {
                    texture_index = (s16)(texture->count_04 - 1);
                }
            }
            render_texture_bind_current_list(texture_index);
        }
        sprite_draw_polygon(input, count, has_texture, value);
        render_set_depth_test(1, 3, 1);
    }

    if ((flags & 0x2000) != 0) {
        material_set_uses_default_texture(0);
    }
}
