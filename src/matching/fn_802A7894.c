typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ResourceBlock {
    u8 pad_000[0x30C];
    u32 field_30C;
    u32 field_310;
    u32 field_314;
    u32 field_318;
    u32 field_31C;
    u32 field_320;
} ResourceBlock;

extern s16 *define_chunk_strips[];
extern s32 open_define_chunks;
extern u32 chunk_draw_flags;
extern u32 forced_strip_keep_mask;
extern u32 forced_strip_set_mask;
extern s32 strip_environment_mapped;
extern u32 gpu_bank1_third_color;
extern s32 chunk_draw_layer;
extern u32 gpu_bank1_first_color;
extern u32 gpu_bank1_second_color;
extern ResourceBlock light_bank1;

extern void material_apply_blend_chunk(u32 value);
extern void material_bind_list_texture(u32 flags, u32 index);
extern void material_apply_material_chunk(u32 flags, s16 *values, u32 *first, u32 *second, u32 *third);
extern void display_list_note_drawn(s32 value);
/* Declared without a prototype: retail passes kind/mode unnarrowed, so this unit did not see the u8 definition. */
extern void material_set_lit_channels();
extern void chunk_gpu_load_material_bank1(u32 flags, s32 arg1, u32 *second, s32 arg3, u32 *first);
extern void fn_8024DA9C(u32 stage, u32 color_operation, u32 alpha_operation, u32 arg3, u32 arg4, u32 arg5);
extern void fn_8024DD6C(u32 value);
extern int material_uses_default_texture(void);
extern void material_bind_default_texture(void);
extern void tev_setup_dual_sample_lit_textured(s32 flag, s32 mode);
extern void tev_setup_untextured_doubled(s32 flag);
extern void tev_setup_lit_textured_five_stage(s32 flag);
extern void tev_setup_dual_sample_lit(s32 flag);
extern void tev_setup_textured_doubled(s32 flag);
extern void strips_indexed_normal_24(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_packed_uv_28(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_colour_28(s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_stream_uv_24(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_stream_uv_packed_uv_28(f32 type, s16 *stream, void *context, s32 value, s32 mode);
extern void strips_indexed_normal_colour_stream_uv_28(f32 type, s16 *stream, void *context, s32 value, s32 mode);

/* Ninja chunk polygon-list walker (vertex kinds 0x29/0x2A, three cached material
   words). Walks the s16 chunk stream until the 0xFF end chunk: bits chunks (1: blend
   setup, 4: cache this list in a slot and return, 5: draw a cached list by recursion),
   tiny texture-id chunks (8..0xF), material chunks (0x10..0x3F) and strip chunks
   (0x40..0x42). Each chunk header is one s16 word: the type in the low byte and the
   strip flags in the high byte. */
void chunk_gpu_walk_strips_bank1(s16 *stream, u32 kind, void *context)
{
    u8 selector;
    s32 alternate;
    u16 length;
    s16 value;
    s32 code;
    s32 flag;
    s32 update;
    s16 attr;
    s32 bits;
    u8 op;
    s16 count;
    s32 extra;
    s16 word;
    u32 first;
    u32 third;
    u32 second;

    selector = kind;
    first = gpu_bank1_first_color;
    third = gpu_bank1_third_color;
    second = gpu_bank1_second_color;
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
                chunk_gpu_walk_strips_bank1(define_chunk_strips[(s16)((word >> 8) & 0xFF)], kind, context);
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
            material_apply_material_chunk(word, stream, &first, &second, &third);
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
            bits &= 0x2A;
            attr = bits;
            strip_environment_mapped = attr & 0x20;
            alternate = attr & 2;
            /* Vertex-format update mode selected on the ignore-specular bit. Both arms
               choose mode 1 in this walker (the specular choice is made per strip below);
               retail keeps the test as the record-form `rlwinm. r30, r4, 0, 30, 30` at
               0x802A7894+0x17C whose cr0 result no branch consumes, and materialises the
               shared constant once (`li r3, 1` +0x168, `mr r25, r3` +0x188). */
            if (alternate) {
                update = 1;
            } else {
                update = 1;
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
            extra = 0;
            if (attr & 4) {
                extra = 0x300;
            }
            display_list_note_drawn(1);
            material_set_lit_channels(&light_bank1, code, kind, update);
            switch ((s16)code) {
            case 0x41:
            case 0x42:
                fn_8024DA9C(0, 1, 4, 0x3C, 0, 0x7D);
                fn_8024DD6C(1);
                switch (selector) {
                case 0x29:
                    if (alternate != 0) {
                        tev_setup_textured_doubled(flag);
                    } else {
                        tev_setup_lit_textured_five_stage(flag);
                    }
                    chunk_gpu_load_material_bank1(extra | 2, 0, &second, 0, &first);
                    strips_indexed_normal_stream_uv_24((f32)(s16)code, stream, context, value, 1);
                    break;
                case 0x2A:
                    if (material_uses_default_texture() != 0) {
                        chunk_gpu_load_material_bank1(extra | 2, 0, &second, 0, &first);
                        material_set_lit_channels(&light_bank1, code, 0x29, update);
                        material_bind_default_texture();
                        tev_setup_dual_sample_lit_textured(flag, 0);
                        strips_indexed_normal_stream_uv_packed_uv_28((f32)(s16)code, stream, context, value, 1);
                    } else {
                        chunk_gpu_load_material_bank1(extra | 4, 0, &second, 0, 0);
                        if (alternate != 0) {
                            tev_setup_textured_doubled(flag);
                        } else {
                            tev_setup_lit_textured_five_stage(flag);
                        }
                        strips_indexed_normal_colour_stream_uv_28((f32)(s16)code, stream, context, value, 1);
                    }
                    break;
                }
                break;
            case 0x40:
                switch (selector) {
                case 0x29:
                    fn_8024DD6C(0);
                    tev_setup_untextured_doubled(flag);
                    chunk_gpu_load_material_bank1(extra | 1, 0, &second, 0, &first);
                    strips_indexed_normal_24(stream, context, value, 1);
                    break;
                case 0x2A:
                    if (material_uses_default_texture() != 0) {
                        chunk_gpu_load_material_bank1(extra | 2, 0, &second, 0, &first);
                        material_set_lit_channels(&light_bank1, code, 0x29, update);
                        material_bind_default_texture();
                        tev_setup_dual_sample_lit(flag);
                        strips_indexed_normal_packed_uv_28(stream, context, value, 1);
                    } else {
                        fn_8024DD6C(0);
                        tev_setup_untextured_doubled(flag);
                        chunk_gpu_load_material_bank1(extra | 4, 0, &second, 0, &first);
                        strips_indexed_normal_colour_28(stream, context, value, 1);
                    }
                    break;
                }
                break;
            }
            stream += length - 1;
        }
    }
}
