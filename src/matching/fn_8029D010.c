typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad_0[0x22];
    u16 field_22;
    u16 field_24;
    u16 field_26;
    u16 field_28;
} MaterialApplyBlendChunkState;

typedef struct {
    u32 values[12];
} MaterialApplyBlendChunkTable;

extern MaterialApplyBlendChunkTable blend_factor_table;
extern u32 material_blend_override;
extern u32 chunk_draw_flags;
extern MaterialApplyBlendChunkState render_state_current;

extern void fn_80251A58(u16 arg0, u16 arg1, u16 arg2, u16 arg3);

void material_apply_blend_chunk(u32 value) {
    MaterialApplyBlendChunkTable table;
    u32 selected0;
    u32 selected1;

    table = blend_factor_table;
    if (chunk_draw_flags & 0x8000) {
        value = material_blend_override;
    }

    selected0 = *(u32 *)((char *)&table + __rlwinm(value, 23, 27, 29));
    selected1 = *(u32 *)((char *)&table + __rlwinm(value, 26, 27, 29));

    render_state_current.field_24 = selected0;
    render_state_current.field_26 = selected1;
    fn_80251A58(render_state_current.field_22, selected0, selected1,
                render_state_current.field_28);
}
