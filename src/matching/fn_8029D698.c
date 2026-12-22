typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct {
    u8 pad_0[0x22];
    u16 field_22;
    u16 field_24;
    u16 field_26;
    u16 field_28;
} MaterialApplyMaterialChunkState;

extern u32 material_blend_override;
extern u32 chunk_draw_flags;
extern float scene_diffuse_offset[4];
extern MaterialApplyMaterialChunkState render_state_current;
extern u32 blend_factor_table[12];

extern void colour_pack_argb_to_rgba(void *arg0, void *arg1);
extern void colour_unpack_rgba_to_argb(void *arg0, void *arg1);
extern void fn_80251A58(u16 arg0, u16 arg1, u16 arg2, u16 arg3);

void material_apply_material_chunk(u32 flags, s16 *values, u8 *out0, u8 *out1, u8 *out2) {
    u8 flag_byte;
    s32 flags_minus;
    s16 first;
    s16 second;
    float scratch[4];
    u32 table[12];
    u32 selected0;
    u32 selected1;
    u32 selector;

    flag_byte = flags;
    flags_minus = (s32)flag_byte - 16;
    if ((flags_minus & 1) != 0) {
        first = values[0];
        second = values[1];
        values += 2;
        if (chunk_draw_flags & 0x10) {
            colour_pack_argb_to_rgba(scene_diffuse_offset, out0);
        } else if (out0 != 0) {
            out0[3] = second;
            out0[0] = (u16)second >> 8;
            out0[1] = first;
            out0[2] = (u16)first >> 8;
            if (chunk_draw_flags & 0x20) {
                colour_unpack_rgba_to_argb(out0, scratch);
                scratch[0] += scene_diffuse_offset[0];
                scratch[1] += scene_diffuse_offset[1];
                scratch[2] += scene_diffuse_offset[2];
                scratch[3] += scene_diffuse_offset[3];
                colour_pack_argb_to_rgba(scratch, out0);
            }
        }
    }
    if ((flags_minus & 2) != 0) {
        first = values[0];
        second = values[1];
        values += 2;
        if (out1 != 0) {
            out1[3] = second;
            out1[0] = (u16)second >> 8;
            out1[1] = first;
            out1[2] = (u16)first >> 8;
        }
    }
    if ((flags_minus & 4) != 0) {
        first = values[0];
        second = values[1];
        if (out2 != 0) {
            out2[3] = second;
            out2[0] = (u16)second >> 8;
            out2[1] = first;
            out2[2] = (u16)first >> 8;
        }
    }

    table[0] = blend_factor_table[0];
    table[1] = blend_factor_table[1];
    table[2] = blend_factor_table[2];
    table[3] = blend_factor_table[3];
    table[4] = blend_factor_table[4];
    table[5] = blend_factor_table[5];
    table[6] = blend_factor_table[6];
    table[7] = blend_factor_table[7];
    table[8] = blend_factor_table[8];
    table[9] = blend_factor_table[9];
    table[10] = blend_factor_table[10];
    table[11] = blend_factor_table[11];
    selector = flags;
    if (chunk_draw_flags & 0x8000) {
        selector = material_blend_override;
    }
    selected0 = *(u32 *)((char *)table + __rlwinm(selector, 23, 27, 29));
    selected1 = *(u32 *)((char *)table + __rlwinm(selector, 26, 27, 29));
    render_state_current.field_24 = selected0;
    render_state_current.field_26 = selected1;
    fn_80251A58(render_state_current.field_22, selected0, selected1,
                render_state_current.field_28);
}
