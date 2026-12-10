typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXBlendMode {
    GX_BM_NONE,
    GX_BM_BLEND,
    GX_BM_LOGIC,
    GX_BM_SUBTRACT
} GXBlendMode;

typedef enum GXBlendFactor {
    GX_BL_ZERO,
    GX_BL_ONE,
    GX_BL_SRCCLR,
    GX_BL_INVSRCCLR,
    GX_BL_SRCALPHA,
    GX_BL_INVSRCALPHA,
    GX_BL_DSTALPHA,
    GX_BL_INVDSTALPHA
} GXBlendFactor;

typedef enum GXLogicOp {
    GX_LO_CLEAR,
    GX_LO_AND,
    GX_LO_REVAND,
    GX_LO_COPY,
    GX_LO_INVAND,
    GX_LO_NOOP,
    GX_LO_XOR,
    GX_LO_OR,
    GX_LO_NOR,
    GX_LO_EQUIV,
    GX_LO_INV,
    GX_LO_REVOR,
    GX_LO_INVCOPY,
    GX_LO_INVOR,
    GX_LO_NAND,
    GX_LO_SET
} GXLogicOp;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
    u32 vertex_limit;
    u32 cp_enable;
    u32 cp_status;
    u32 cp_clear;
    u32 vertex_descriptor_low;
    u32 vertex_descriptor_high;
    u32 vertex_attribute_a[8];
    u32 vertex_attribute_b[8];
    u32 vertex_attribute_c[8];
    u32 line_point_size;
    u32 matrix_index_a;
    u32 matrix_index_b;
    u32 index_base[4];
    u32 index_stride[4];
    u32 ambient_color[2];
    u32 material_color[2];
    u32 texture_size_0[8];
    u32 texture_size_1[8];
    u32 scissor_top_left;
    u32 scissor_bottom_right;
    u32 texture_reference[8];
    u32 indirect_reference;
    u32 bp_mask;
    u32 indirect_texture_scale_0;
    u32 indirect_texture_scale_1;
    u32 tev_color[16];
    u32 tev_alpha[16];
    u32 tev_konst_select[8];
    u32 color_mode_0;
} GXData;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

void fn_80251A58(
    u32 type,
    u32 src_factor,
    u32 dst_factor,
    u32 op
) {
    GXData *data = gx;
    u32 register_value = data->color_mode_0;

    register_value = __rlwimi(
        register_value, type == GX_BM_SUBTRACT, 11, 20, 20
    );
    register_value = __rlwimi(register_value, type, 0, 31, 31);
    register_value = __rlwimi(
        register_value, type == GX_BM_LOGIC, 1, 30, 30
    );
    register_value = __rlwimi(register_value, op, 12, 16, 19);
    register_value = __rlwimi(register_value, src_factor, 8, 21, 23);
    register_value = __rlwimi(register_value, dst_factor, 5, 24, 26);

    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = register_value;
    data->color_mode_0 = register_value;
    data->bp_sent = 0;
}
