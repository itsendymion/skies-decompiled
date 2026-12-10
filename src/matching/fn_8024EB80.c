typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXFBClamp {
    GX_CLAMP_NONE,
    GX_CLAMP_TOP,
    GX_CLAMP_BOTTOM,
    GX_CLAMP_BOTH
} GXFBClamp;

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
    u32 pixel_engine_control;
    u32 copy_display_source;
    u32 copy_display_size;
    u32 copy_display_stride;
    u32 copy_display_control;
    u32 copy_texture_source;
    u32 copy_texture_size;
    u32 copy_texture_stride;
    u32 copy_texture_control;
} GXData;

extern GXData *gx;

void fn_8024EB80(GXFBClamp clamp) {
    GXData *data = gx;
    u8 clamp_top = (clamp & GX_CLAMP_TOP) == GX_CLAMP_TOP;
    u8 clamp_bottom =
        (clamp & GX_CLAMP_BOTTOM) == GX_CLAMP_BOTTOM;

    data->copy_display_control =
        (data->copy_display_control & ~(1 << 0)) | clamp_top;
    data->copy_display_control =
        (data->copy_display_control & ~(1 << 1)) |
        (clamp_bottom << 1);
    data->copy_texture_control =
        (data->copy_texture_control & ~(1 << 0)) | clamp_top;
    data->copy_texture_control =
        (data->copy_texture_control & ~(1 << 1)) |
        (clamp_bottom << 1);
}
