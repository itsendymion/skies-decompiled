typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef union EffectColor {
    u32 rgba;
    u8 channel[4];
} EffectColor;

typedef struct DrawInputs {
    u32 kind;
    void *vertices;
} DrawInputs;

extern s16 *define_chunk_strips[];
extern s32 open_define_chunks;
extern u32 chunk_draw_flags;
extern u32 forced_strip_keep_mask;
extern u32 forced_strip_set_mask;
extern s32 strip_environment_mapped;
extern s32 chunk_draw_layer;
extern u32 cpu_effect_first_color;
extern u32 cpu_effect_second_color;

extern void material_apply_blend_chunk(u32 command);
extern void material_bind_list_texture(u32 flags, s32 value);
extern void material_apply_material_chunk(u32 flags, s16 *values, u32 *first, u32 *second, u32 *third);
extern void display_list_note_drawn(s32 value);
extern void view_load_screen_texture_matrix(s32 mode);
extern void fn_8024DA9C(u32 stage, u32 color_operation, u32 alpha_operation, u32 arg3, u32 arg4, u32 arg5);
extern void fn_8024DD6C(u32 value);
extern s32 material_uses_default_texture(void);
extern void material_bind_default_texture(void);
extern void material_set_unlit_channels(s32 code, u32 kind, s32 mode);
extern void tev_setup_untextured(s32 flag);
extern void tev_setup_textured_plus_second_colour(s32 flag);
extern void tev_setup_textured(s32 flag);
extern void tev_setup_dual_sample(s32 flag);
extern void tev_setup_dual_sample_textured(s32 flag, s32 mode);
extern void chunk_gpu_load_material_simple_light2(u32 flags, s32 arg1, s32 arg2, u32 *second, u32 *first);
extern void strips_direct_vec3(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_16_byte_positions(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_selfnormal_16(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_packed_uv_16(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_colour_16(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_selfnormal_packed_uv_16(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_selfnormal_colour_16(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_selfnormal_12(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_24(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_28(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_28_second(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_packed_uv_28(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_colour_28(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_packed_uv_28_second(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_colour_28_second(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_16_byte_skipping(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_selfnormal_packed_uv_16_skipping(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_selfnormal_colour_16_skipping(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_12_byte_skipping(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_28_skipping(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_packed_uv_28_skipping(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_colour_28_skipping(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_24_skipping(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_stream_uv_12(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_stream_uv_16(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_stream_uv_colour_16(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_counted_uv_colour_16(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_stream_uv_24(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_stream_uv_28(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_stream_uv_colour_28(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_direct_normal_counted_uv_colour_28(f32 type, s16 *stream, void *context, s32 value, s32 mode);

/* Walks a 0xFF-terminated effect display-command stream: state commands, registered sub-streams, colour
 * updates and draw commands dispatched by opcode layer, attribute bits and the kind byte. */
void chunk_cpu_walk_strips_effect(s16 *commands, u32 kind, void *vertices)
{
    DrawInputs draw;
    s16 *stream;
    u8 selector;
    u16 length;
    s16 value;
    s32 code;
    s32 flag;
    s32 mode;
    s16 attr;
    s32 plain;
    s32 extra;
    s16 count;
    s32 word;
    u8 op;
    EffectColor first;
    EffectColor second;

    stream = commands;
    draw.vertices = vertices;
    draw.kind = kind;
    selector = draw.kind;
    first.rgba = cpu_effect_first_color;
    second.rgba = cpu_effect_second_color;
    while ((word = *stream++) != 0xFF) {
        op = word & 0xFF;
        code = op;
        if ((s32)op < 8) {
            switch ((s16)code) {
            case 1:
                material_apply_blend_chunk(word);
                break;
            case 4:
                define_chunk_strips[(s16)((word >> 8) & 0xFF)] = stream;
                open_define_chunks++;
                return;
            case 5:
                chunk_cpu_walk_strips_effect(define_chunk_strips[(s16)((word >> 8) & 0xFF)], draw.kind, draw.vertices);
                open_define_chunks--;
                break;
            }
        } else if ((s16)code < 0x10) {
            material_bind_list_texture(word, *stream++);
            if ((*stream & 0x18) != 0) {
                stream += 8;
            }
        } else if ((s16)code < 0x40) {
            count = *stream++;
            material_apply_material_chunk(word, stream, &first.rgba, 0, &second.rgba);
            stream += count;
        } else {
            value = stream[1];
            length = *(u16 *)stream;
            stream += 2;
            if (chunk_draw_flags & 0x800) {
                word = (s16)(word & forced_strip_keep_mask);
                word = (s16)(word | forced_strip_set_mask);
            }
            attr = (s16)(word >> 8);
            strip_environment_mapped = attr & 0x20;
            if (attr & 1) {
                mode = 0;
                plain = 0;
            } else if (attr & 2) {
                mode = 2;
                plain = 0;
            } else {
                mode = 1;
                plain = 1;
            }
            if (attr & 8) {
                flag = 1;
                if (chunk_draw_layer == 1) {
                    stream += length - 1;
                    continue;
                }
            } else {
                flag = 0;
                switch (chunk_draw_layer) {
                case 2:
                case 3:
                case 4:
                    stream += length - 1;
                    continue;
                }
            }
            if (chunk_draw_flags & 0x200) {
                first.channel[0] = 0xFF;
                first.channel[1] = 0xFF;
                first.channel[2] = 0xFF;
            }
            extra = 0;
            if (attr & 4) {
                extra = 0x300;
            }
            display_list_note_drawn(1);
            switch ((s16)code) {
            case 0x41:
            case 0x42:
                if (attr & 0x40) {
                    view_load_screen_texture_matrix(0);
                    fn_8024DA9C(0, 0, 1, 0x1E, 0, 0x7D);
                    fn_8024DD6C(1);
                    switch (selector) {
                    case 0x29:
                        material_set_unlit_channels(code, draw.kind, mode);
                        if (plain) {
                            tev_setup_textured_plus_second_colour(flag);
                        } else {
                            tev_setup_textured(flag);
                        }
                        chunk_gpu_load_material_simple_light2(extra | 0x1001, 0, 0, &second.rgba, &first.rgba);
                        strips_direct_normal_24_skipping(stream, draw.vertices, value, 0);
                        break;
                    case 0x2A:
                        if (material_uses_default_texture() != 0) {
                            material_set_unlit_channels(code, 0x29, 0);
                            material_bind_default_texture();
                            tev_setup_dual_sample_textured(flag, 1);
                            strips_direct_normal_packed_uv_28_skipping(stream, draw.vertices, value, 0);
                        } else {
                            material_set_unlit_channels(code, draw.kind, mode);
                            tev_setup_textured(flag);
                            strips_direct_normal_colour_28_skipping(stream, draw.vertices, value, 0);
                        }
                        break;
                    case 0x2B:
                        material_set_unlit_channels(code, draw.kind, mode);
                        if (plain) {
                            tev_setup_textured_plus_second_colour(flag);
                        } else {
                            tev_setup_textured(flag);
                        }
                        chunk_gpu_load_material_simple_light2(extra | 0x1001, 0, 0, &second.rgba, &first.rgba);
                        strips_direct_normal_28_skipping(stream, draw.vertices, value, 0);
                        break;
                    case 0x22:
                        material_set_unlit_channels(code, draw.kind, mode);
                        tev_setup_textured(flag);
                        chunk_gpu_load_material_simple_light2(extra | 0x3003, 0, 0, 0, &first.rgba);
                        strips_direct_12_byte_skipping(stream, draw.vertices, value, 0);
                        break;
                    case 0x24:
                        material_set_unlit_channels(code, draw.kind, mode);
                        tev_setup_textured(flag);
                        chunk_gpu_load_material_simple_light2(extra | 0x3003, 0, 0, 0, &first.rgba);
                        strips_direct_16_byte_skipping(stream, draw.vertices, value, 0);
                        break;
                    case 0x23:
                        if (material_uses_default_texture() != 0) {
                            material_set_unlit_channels(code, 0x29, 0);
                            material_bind_default_texture();
                            tev_setup_dual_sample_textured(flag, 1);
                            strips_direct_selfnormal_packed_uv_16_skipping(stream, draw.vertices, value, 0);
                        } else {
                            material_set_unlit_channels(code, draw.kind, mode);
                            tev_setup_textured(flag);
                            strips_direct_selfnormal_colour_16_skipping(stream, draw.vertices, value, 0);
                        }
                        break;
                    }
                } else {
                    fn_8024DA9C(0, 1, 4, 0x3C, 0, 0x7D);
                    fn_8024DD6C(1);
                    switch (selector) {
                    case 0x29:
                        material_set_unlit_channels(code, draw.kind, mode);
                        if (plain) {
                            tev_setup_textured_plus_second_colour(flag);
                        } else {
                            tev_setup_textured(flag);
                        }
                        chunk_gpu_load_material_simple_light2(extra | 0x1001, 0, 0, &second.rgba, &first.rgba);
                        strips_direct_normal_stream_uv_24((f32)(s16)code, stream, draw.vertices, value, 0);
                        break;
                    case 0x2B:
                        material_set_unlit_channels(code, draw.kind, mode);
                        if (plain) {
                            tev_setup_textured_plus_second_colour(flag);
                        } else {
                            tev_setup_textured(flag);
                        }
                        chunk_gpu_load_material_simple_light2(extra | 0x1001, 0, 0, &second.rgba, &first.rgba);
                        strips_direct_normal_stream_uv_28((f32)(s16)code, stream, draw.vertices, value, 0);
                        break;
                    case 0x2A:
                        if (material_uses_default_texture() != 0) {
                            material_set_unlit_channels(code, 0x29, 0);
                            material_bind_default_texture();
                            tev_setup_dual_sample_textured(flag, 0);
                            strips_direct_normal_stream_uv_colour_28((f32)(s16)code, stream, draw.vertices, value, 0);
                        } else {
                            material_set_unlit_channels(code, draw.kind, mode);
                            tev_setup_textured(flag);
                            strips_direct_normal_counted_uv_colour_28((f32)(s16)code, stream, draw.vertices, value, 0);
                        }
                        break;
                    case 0x22:
                        material_set_unlit_channels(code, draw.kind, mode);
                        tev_setup_textured(flag);
                        chunk_gpu_load_material_simple_light2(extra | 0x3003, 0, 0, 0, &first.rgba);
                        strips_direct_stream_uv_12((f32)(s16)code, stream, draw.vertices, value, 0);
                        break;
                    case 0x24:
                        material_set_unlit_channels(code, draw.kind, mode);
                        tev_setup_textured(flag);
                        chunk_gpu_load_material_simple_light2(extra | 0x3003, 0, 0, 0, &first.rgba);
                        strips_direct_stream_uv_16((f32)(s16)code, stream, draw.vertices, value, 0);
                        break;
                    case 0x23:
                        if (material_uses_default_texture() != 0) {
                            material_set_unlit_channels(code, 0x29, 0);
                            material_bind_default_texture();
                            tev_setup_dual_sample_textured(flag, 0);
                            strips_direct_stream_uv_colour_16((f32)(s16)code, stream, draw.vertices, value, 0);
                        } else {
                            material_set_unlit_channels(code, draw.kind, mode);
                            tev_setup_textured(flag);
                            strips_direct_counted_uv_colour_16((f32)(s16)code, stream, draw.vertices, value, 0);
                        }
                        break;
                    }
                }
                break;
            case 0x40:
                if (attr & 0x40) {
                    view_load_screen_texture_matrix(0);
                    fn_8024DA9C(0, 0, 1, 0x1E, 0, 0x7D);
                    fn_8024DD6C(1);
                    switch (selector) {
                    case 0x29:
                        material_set_unlit_channels(code, draw.kind, mode);
                        if (plain) {
                            tev_setup_textured_plus_second_colour(flag);
                        } else {
                            tev_setup_textured(flag);
                        }
                        chunk_gpu_load_material_simple_light2(extra | 0x1001, 0, 0, &second.rgba, &first.rgba);
                        strips_direct_normal_24(stream, draw.vertices, value, 0);
                        break;
                    case 0x2B:
                        material_set_unlit_channels(code, draw.kind, mode);
                        if (plain) {
                            tev_setup_textured_plus_second_colour(flag);
                        } else {
                            tev_setup_textured(flag);
                        }
                        chunk_gpu_load_material_simple_light2(extra | 0x1001, 0, 0, &second.rgba, &first.rgba);
                        strips_direct_normal_28_second(stream, draw.vertices, value, 0);
                        break;
                    case 0x2A:
                        if (material_uses_default_texture() != 0) {
                            material_set_unlit_channels(code, 0x29, 0);
                            material_bind_default_texture();
                            tev_setup_dual_sample_textured(flag, 1);
                            strips_direct_normal_packed_uv_28_second(stream, draw.vertices, value, 0);
                        } else {
                            material_set_unlit_channels(code, draw.kind, mode);
                            tev_setup_textured(flag);
                            strips_direct_normal_colour_28_second(stream, draw.vertices, value, 0);
                        }
                        break;
                    case 0x22:
                        material_set_unlit_channels(code, draw.kind, mode);
                        tev_setup_textured(flag);
                        chunk_gpu_load_material_simple_light2(extra | 0x3003, 0, 0, 0, &first.rgba);
                        strips_direct_selfnormal_12(stream, draw.vertices, value, 0);
                        break;
                    case 0x24:
                        material_set_unlit_channels(code, draw.kind, mode);
                        tev_setup_textured(flag);
                        chunk_gpu_load_material_simple_light2(extra | 0x3003, 0, 0, 0, &first.rgba);
                        strips_direct_selfnormal_16(stream, draw.vertices, value, 0);
                        break;
                    case 0x23:
                        if (material_uses_default_texture() != 0) {
                            material_set_unlit_channels(code, 0x29, 0);
                            material_bind_default_texture();
                            tev_setup_dual_sample_textured(flag, 1);
                            strips_direct_selfnormal_packed_uv_16(stream, draw.vertices, value, 0);
                        } else {
                            material_set_unlit_channels(code, draw.kind, mode);
                            tev_setup_textured(flag);
                            strips_direct_selfnormal_colour_16(stream, draw.vertices, value, 0);
                        }
                        break;
                    }
                } else {
                    fn_8024DD6C(0);
                    switch (selector) {
                    case 0x29:
                        material_set_unlit_channels(code, draw.kind, mode);
                        tev_setup_untextured(flag);
                        chunk_gpu_load_material_simple_light2(extra | 0x3001, 0, 0, 0, &first.rgba);
                        strips_direct_normal_24(stream, draw.vertices, value, 0);
                        break;
                    case 0x2A:
                        if (material_uses_default_texture() != 0) {
                            material_set_unlit_channels(code, 0x29, 0);
                            material_bind_default_texture();
                            tev_setup_dual_sample(flag);
                            strips_direct_normal_packed_uv_28(stream, draw.vertices, value, 0);
                        } else {
                            material_set_unlit_channels(code, draw.kind, mode);
                            tev_setup_untextured(flag);
                            material_set_unlit_channels(code, draw.kind, 0);
                            strips_direct_normal_colour_28(stream, draw.vertices, value, 0);
                        }
                        break;
                    case 0x2B:
                        material_set_unlit_channels(code, draw.kind, mode);
                        tev_setup_untextured(flag);
                        chunk_gpu_load_material_simple_light2(extra | 0x3001, 0, 0, 0, &first.rgba);
                        strips_direct_normal_28(stream, draw.vertices, value, 0);
                        break;
                    case 0x22:
                        material_set_unlit_channels(code, draw.kind, mode);
                        tev_setup_untextured(flag);
                        chunk_gpu_load_material_simple_light2(extra | 0x3003, 0, 0, 0, &first.rgba);
                        strips_direct_vec3(stream, draw.vertices, value, 0);
                        break;
                    case 0x24:
                        material_set_unlit_channels(code, draw.kind, mode);
                        tev_setup_untextured(flag);
                        chunk_gpu_load_material_simple_light2(extra | 0x3003, 0, 0, 0, &first.rgba);
                        strips_direct_16_byte_positions(stream, draw.vertices, value, 0);
                        break;
                    case 0x23:
                        if (material_uses_default_texture() != 0) {
                            material_set_unlit_channels(code, 0x29, 0);
                            material_bind_default_texture();
                            tev_setup_dual_sample(flag);
                            strips_direct_packed_uv_16(stream, draw.vertices, value, 0);
                        } else {
                            material_set_unlit_channels(code, draw.kind, mode);
                            tev_setup_untextured(flag);
                            strips_direct_colour_16(stream, draw.vertices, value, 0);
                        }
                        break;
                    }
                }
                break;
            }
            stream += length - 1;
        }
    }
}
