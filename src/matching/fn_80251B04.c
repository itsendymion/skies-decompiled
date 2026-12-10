typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXBool {
    GX_FALSE,
    GX_TRUE
} GXBool;

typedef enum GXCompare {
    GX_NEVER,
    GX_LESS,
    GX_EQUAL,
    GX_LEQUAL,
    GX_GREATER,
    GX_NEQUAL,
    GX_GEQUAL,
    GX_ALWAYS
} GXCompare;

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
    u32 color_mode_1;
    u32 depth_mode;
} GXData;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

void fn_80251B04(
    GXBool compare_enable,
    GXCompare function,
    GXBool update_enable
) {
    GXData *data = gx;
    u32 register_value = data->depth_mode;

    register_value =
        __rlwimi(register_value, compare_enable, 0, 31, 31);
    register_value = __rlwimi(register_value, function, 1, 28, 30);
    register_value =
        __rlwimi(register_value, update_enable, 4, 27, 27);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = register_value;
    data->depth_mode = register_value;
    data->bp_sent = 0;
}
