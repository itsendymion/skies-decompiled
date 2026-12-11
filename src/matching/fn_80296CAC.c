typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RenderSetBlendSideState {
    u8 pad_00[0x22];
    u16 blend_type_22;
    u16 source_factor_24;
    u16 destination_factor_26;
    u16 logic_op_28;
} RenderSetBlendSideState;

extern RenderSetBlendSideState render_state_current;

extern void fn_80251A58(u32 type, u32 source, u32 destination, u32 operation);

void render_set_blend_side(s32 side, s32 kind)
{
    s32 table[12] = { 0, 0, 6, 2, 7, 3, 5, 3, 4, 2, 1, 0 };

    render_state_current.blend_type_22 = 1;
    render_state_current.logic_op_28 = 5;
    if (kind == 0) {
        render_state_current.source_factor_24 = 5;
        render_state_current.destination_factor_26 = 4;
    } else if (kind == 1) {
        render_state_current.destination_factor_26 = 5;
        render_state_current.source_factor_24 = 4;
    } else if (side == 0) {
        render_state_current.source_factor_24 = table[kind];
    } else {
        render_state_current.destination_factor_26 = table[kind];
    }
    fn_80251A58(render_state_current.blend_type_22, render_state_current.source_factor_24, render_state_current.destination_factor_26, render_state_current.logic_op_28);
}
