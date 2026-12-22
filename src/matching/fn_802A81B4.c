typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern s16 *define_chunk_strips[];
extern s32 open_define_chunks;
extern u32 chunk_draw_flags;
extern u32 forced_strip_keep_mask;
extern u32 forced_strip_set_mask;
extern s32 bank2_strips_all_translucent;
extern s32 chunk_draw_layer;
extern u32 gpu_bank2_first_color;
extern u32 gpu_bank2_second_color;
extern s32 light_bank2[];

extern void material_apply_blend_chunk(u32 command);
extern void view_load_screen_texture_matrix(s32 mode);
extern void material_bind_list_texture(u32 flags, s32 value);
extern void material_apply_material_chunk(u32 flags, s16 *values, u32 *first, u32 *second, s32 mode);
extern void display_list_note_drawn(s32 value);
extern void material_set_lit_channels(s32 *table, s32 type, u32 kind, s32 mode);
extern void chunk_gpu_load_material_bank2(u32 flags, s32 arg1, u32 *second, s32 arg3, u32 *first);
extern void fn_8024DA9C(u32 stage, u32 color_operation, u32 alpha_operation, u32 arg3, u32 arg4, u32 arg5);
extern void fn_8024DD6C(u32 value);
extern s32 material_uses_default_texture(void);
extern void material_bind_default_texture(void);
extern void tev_setup_dual_sample_lit_textured(s32 flag, s32 mode);
extern void tev_setup_untextured_doubled(s32 flag);
extern void tev_setup_lit_textured_five_stage(s32 flag);
extern void tev_setup_dual_sample_lit(s32 flag);
extern void tev_setup_textured_doubled(s32 flag);
extern void strips_indexed_normal_24(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_packed_uv_28(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_colour_28(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_packed_uv_28_second(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_colour_28_second(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_stream_uv_24(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_stream_uv_packed_uv_28(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_colour_stream_uv_28(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_packed_uv_28_skipping(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_colour_28_skipping(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_24_skipping(s16 *stream, void *context, s32 value, s32 mode);

void chunk_gpu_walk_strips_bank2(s16 *stream, u32 kind, void *context)
{
    u8 selector;
    u16 length;
    s16 value;
    s32 flag;
    s32 attr;
    s16 bits;
    s32 code;
    u8 op;
    s32 extra;
    s16 count;
    s32 word;
    u32 first;
    u32 second;

    selector = kind;
    first = gpu_bank2_first_color;
    second = gpu_bank2_second_color;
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
                chunk_gpu_walk_strips_bank2(define_chunk_strips[(s16)((word >> 8) & 0xFF)], kind, context);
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
            material_apply_material_chunk(word, stream, &first, &second, 0);
            stream += count;
        } else {
            value = stream[1];
            length = *(u16 *)stream;
            stream += 2;
            if (chunk_draw_flags & 0x800) {
                word = (s16)(word & forced_strip_keep_mask);
                word = (s16)(word | forced_strip_set_mask);
            }
            bits = word;
            bits >>= 8;
            if (bank2_strips_all_translucent != 0) {
                bits |= 8;
            }
            attr = bits;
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
            extra = 0;
            if (attr & 4) {
                extra = 0x300;
            }
            display_list_note_drawn(1);
            material_set_lit_channels(light_bank2, code, kind, 1);
            switch (selector) {
            case 0x29:
                chunk_gpu_load_material_bank2(extra | 1, 0, &second, 0, &first);
                break;
            case 0x2A:
                chunk_gpu_load_material_bank2(extra | 4, 0, &second, 0, 0);
                break;
            }
            switch ((s16)code) {
            case 0x41:
            case 0x42:
                if (attr & 0x40) {
                    view_load_screen_texture_matrix(0);
                    fn_8024DA9C(0, 0, 1, 0x1E, 0, 0x7D);
                    switch (selector) {
                    case 0x29:
                        fn_8024DD6C(1);
                        if (attr & 2) {
                            tev_setup_textured_doubled(flag);
                        } else {
                            tev_setup_lit_textured_five_stage(flag);
                        }
                        strips_indexed_normal_24_skipping(stream, context, value, 0);
                        break;
                    case 0x2A:
                        if (material_uses_default_texture() != 0) {
                            chunk_gpu_load_material_bank2(extra | 2, 0, &second, 0, &first);
                            material_set_lit_channels(light_bank2, code, 0x29, 1);
                            material_bind_default_texture();
                            tev_setup_dual_sample_lit_textured(flag, 1);
                            strips_indexed_normal_packed_uv_28_skipping(stream, context, value, 0);
                        } else {
                            fn_8024DD6C(1);
                            if (attr & 2) {
                                tev_setup_textured_doubled(flag);
                            } else {
                                tev_setup_lit_textured_five_stage(flag);
                            }
                            strips_indexed_normal_colour_28_skipping(stream, context, value, 0);
                        }
                        break;
                    }
                } else {
                    fn_8024DA9C(0, 1, 4, 0x3C, 0, 0x7D);
                    switch (selector) {
                    case 0x29:
                        fn_8024DD6C(1);
                        if (attr & 2) {
                            tev_setup_textured_doubled(flag);
                        } else {
                            tev_setup_lit_textured_five_stage(flag);
                        }
                        strips_indexed_normal_stream_uv_24((f32)(s16)code, stream, context, value, 0);
                        break;
                    case 0x2A:
                        if (material_uses_default_texture() != 0) {
                            chunk_gpu_load_material_bank2(extra | 2, 0, &second, 0, &first);
                            material_set_lit_channels(light_bank2, code, 0x29, 1);
                            material_bind_default_texture();
                            tev_setup_dual_sample_lit_textured(flag, 0);
                            strips_indexed_normal_stream_uv_packed_uv_28((f32)(s16)code, stream, context, value, 0);
                        } else {
                            fn_8024DD6C(1);
                            if (attr & 2) {
                                tev_setup_textured_doubled(flag);
                            } else {
                                tev_setup_lit_textured_five_stage(flag);
                            }
                            strips_indexed_normal_colour_stream_uv_28((f32)(s16)code, stream, context, value, 0);
                        }
                        break;
                    }
                }
                break;
            case 0x40:
                if (attr & 0x40) {
                    view_load_screen_texture_matrix(0);
                    fn_8024DA9C(0, 0, 1, 0x1E, 0, 0x7D);
                    switch (selector) {
                    case 0x29:
                        fn_8024DD6C(1);
                        if (attr & 2) {
                            tev_setup_textured_doubled(flag);
                        } else {
                            tev_setup_lit_textured_five_stage(flag);
                        }
                        strips_indexed_normal_24(stream, context, value, 0);
                        break;
                    case 0x2A:
                        if (material_uses_default_texture() != 0) {
                            chunk_gpu_load_material_bank2(extra | 2, 0, &second, 0, &first);
                            material_set_lit_channels(light_bank2, code, 0x29, 1);
                            material_bind_default_texture();
                            tev_setup_dual_sample_lit_textured(flag, 1);
                            strips_indexed_normal_packed_uv_28_second(stream, context, value, 0);
                        } else {
                            fn_8024DD6C(1);
                            if (attr & 2) {
                                tev_setup_textured_doubled(flag);
                            } else {
                                tev_setup_lit_textured_five_stage(flag);
                            }
                            strips_indexed_normal_colour_28_second(stream, context, value, 0);
                        }
                        break;
                    }
                } else {
                    switch (selector) {
                    case 0x29:
                        fn_8024DD6C(0);
                        tev_setup_untextured_doubled(flag);
                        strips_indexed_normal_24(stream, context, value, 0);
                        break;
                    case 0x2A:
                        if (material_uses_default_texture() != 0) {
                            chunk_gpu_load_material_bank2(extra | 2, 0, &second, 0, &first);
                            material_set_lit_channels(light_bank2, code, 0x29, 1);
                            material_bind_default_texture();
                            tev_setup_dual_sample_lit(flag);
                            strips_indexed_normal_packed_uv_28(stream, context, value, 0);
                        } else {
                            fn_8024DD6C(0);
                            tev_setup_untextured_doubled(flag);
                            strips_indexed_normal_colour_28(stream, context, value, 0);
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
