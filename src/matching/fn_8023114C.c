typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern u32 draw_stream_first_color;
extern u32 draw_stream_second_color;
extern f32 chunk_draw_view_axis[4];

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern s32 render_matrix_invert(void *matrix);
extern void render_matrix_current_transform_direction(f32 *source, f32 *destination);
extern void render_matrix_pop(void);
extern void material_apply_blend_chunk(u32 command);
extern void material_bind_list_texture(u32 flags, s32 value);
extern void material_apply_material_chunk(u32 flags, s16 *values, u32 *first, u32 *second, s32 mode);
extern void display_list_note_drawn(s32 value);
extern void fn_8024FA9C(u32 value);
extern void fn_8024FAE0(u32 slot, u32 value, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
extern void chunk_draw_lighting_colours(u32 *first, u32 *second);
extern void chunk_draw_setup_translucent_tev(s32 mode);
extern void chunk_draw_send_strips(s16 *stream, void *context, s32 count, f32 *matrix);

void draw_command_stream_run(s16 *stream, char kind, void *context, s32 mode)
{
    u32 first;
    u32 second;
    f32 matrix[4];
    s32 op;
    s16 type;
    s32 count;
    u16 length;
    s32 value;
    s32 selector;

    first = draw_stream_first_color;
    second = draw_stream_second_color;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_invert(0);
    render_matrix_current_transform_direction(chunk_draw_view_axis, matrix);
    render_matrix_pop();
    selector = kind;
    while ((op = *stream++) != 0xFF) {
        type = op & 0xFF;
        if (type < 8) {
            switch (type) {
            case 1:
                material_apply_blend_chunk(op);
                break;
            case 4:
                return;
            case 2:
            case 3:
            case 5:
            case 6:
            case 7:
                break;
            }
        } else if (type < 0x10) {
            material_bind_list_texture(op, *stream++);
            if ((*stream & 0x18) != 0) {
                stream += 8;
            }
        } else if (type < 0x40) {
            count = *stream++;
            material_apply_material_chunk(op, stream, &first, &second, 0);
            stream += count;
        } else {
            value = stream[1];
            length = *(u16 *)stream;
            stream += 2;
            if ((op & 0x800) == 0) {
                if (mode != 0) {
                    stream += length - 1;
                    continue;
                }
            } else if (mode != 1) {
                stream += length - 1;
                continue;
            }
            display_list_note_drawn(1);
            if (selector == '*' && type == 0x41) {
                fn_8024FA9C(2);
                fn_8024FAE0(4, 0, 0, 1, 0, 2, 2);
                fn_8024FAE0(1, 1, 0, 0, 0xC0, 2, 2);
                fn_8024FAE0(3, 1, 0, 0, 0xC0, 2, 1);
                chunk_draw_lighting_colours(&first, &second);
                chunk_draw_setup_translucent_tev(mode);
                chunk_draw_send_strips(stream, context, value, matrix);
            }
            stream += length - 1;
        }
    }
}
