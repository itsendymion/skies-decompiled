typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXTexFmt {
    GX_TF_C4 = 8,
    GX_TF_C8 = 9,
    GX_TF_C14X2 = 10
} GXTexFmt;

typedef struct GXTexObj GXTexObj;

typedef struct GXTexRegion {
    u32 image_1;
    u32 image_2;
    u32 mode_0;
    u32 mode_1;
} GXTexRegion;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
    u16 vertex_count_not;
    u16 vertex_limit;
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
    u8 copy_texture_depth;
    u32 general_mode;
    GXTexRegion texture_regions[8];
    GXTexRegion color_indexed_texture_regions[4];
    u32 next_texture_region;
    u32 next_color_indexed_texture_region;
} GXData;

extern GXData *gx;
extern GXTexFmt fn_80250220(const GXTexObj *texture);

GXTexRegion *fn_8024B210(GXTexObj *texture, u32 texture_map)
{
    GXTexFmt format = fn_80250220(texture);

    if (format != GX_TF_C4 && format != GX_TF_C8 &&
        format != GX_TF_C14X2) {
        return &gx->texture_regions[gx->next_texture_region++ & 7];
    }
    else {
        return &gx->color_indexed_texture_regions[
            gx->next_color_indexed_texture_region++ & 3];
    }
}
