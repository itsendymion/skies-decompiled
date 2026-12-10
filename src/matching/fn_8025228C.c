typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
    f32 f32;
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
    u32 pixel_engine_control;
    u32 copy_display_source;
    u32 copy_display_size;
    u32 copy_display_stride;
    u32 copy_display_control;
    u32 copy_texture_source;
    u32 copy_texture_size;
    u32 copy_texture_stride;
    u32 copy_texture_control;
    u8 copy_texture_z;
    u32 general_mode;
    u32 texture_regions[32];
    u32 color_index_texture_regions[16];
    u32 next_texture_region;
    u32 next_color_index_texture_region;
    u32 texture_lookup_regions[80];
    void *texture_region_callback;
    void *texture_lookup_region_callback;
    u32 normal_type;
    u8 has_normals;
    u8 has_binormals;
    u32 projection_type;
    f32 projection_matrix[6];
    f32 viewport_left;
    f32 viewport_top;
    f32 viewport_width;
    f32 viewport_height;
    f32 viewport_near_z;
    f32 viewport_far_z;
    u8 field_range_enabled;
    f32 field_side_x;
} GXData;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

extern f32 lbl_8034C900;
extern f32 lbl_8034C904;
extern f32 lbl_8034C908;

extern void fn_80251D7C(f32 near_z, f32 side_x);

void fn_8025228C(
    u32 field,
    f32 left,
    f32 top,
    f32 width,
    f32 height,
    f32 near_z,
    f32 far_z
) {
    GXData *data;
    f32 scale_x;
    f32 offset_z;
    f32 scale_y;
    f32 scale_z;
    f32 offset_x;
    f32 offset_y;
    f32 z_min;
    f32 z_max;

    if (field == 0) {
        top -= lbl_8034C900;
    }

    scale_x = width * lbl_8034C900;
    scale_y = -height * lbl_8034C900;
    offset_x = lbl_8034C904 + (left + width * lbl_8034C900);
    offset_y = lbl_8034C904 + (top + height * lbl_8034C900);
    z_min = lbl_8034C908 * near_z;
    offset_z = lbl_8034C908 * far_z;
    z_max = offset_z;
    scale_z = z_max - z_min;

    data = gx;
    data->viewport_left = left;
    data->viewport_top = top;
    data->viewport_width = width;
    data->viewport_height = height;
    data->viewport_near_z = near_z;
    data->viewport_far_z = far_z;

    if (data->field_range_enabled != 0) {
        fn_80251D7C(near_z, data->field_side_x);
    }

    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x5101A;
    GXWGFifo.f32 = scale_x;
    GXWGFifo.f32 = scale_y;
    GXWGFifo.f32 = scale_z;
    GXWGFifo.f32 = offset_x;
    GXWGFifo.f32 = offset_y;
    GXWGFifo.f32 = offset_z;
    gx->bp_sent = 1;
}
