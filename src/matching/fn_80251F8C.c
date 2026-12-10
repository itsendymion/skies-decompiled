typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef enum GXProjectionType {
    GX_PERSPECTIVE,
    GX_ORTHOGRAPHIC
} GXProjectionType;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
    f32 f32;
} PPCWGPipe;

typedef struct GXTextureRegion {
    u32 image_1;
    u32 image_2;
    u16 even_size;
    u16 odd_size;
    u8 mipmap_32_bit;
    u8 cached;
} GXTextureRegion;

typedef struct GXPaletteObject {
    u32 texture_lookup;
    u32 load_command;
    u16 entry_count;
} GXPaletteObject;

typedef struct GXPaletteRegion {
    u32 load_command;
    GXPaletteObject palette;
} GXPaletteRegion;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
    u16 vertex_count_previous;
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
    u8 copy_texture_z;
    u32 general_mode;
    GXTextureRegion texture_regions[8];
    GXTextureRegion indexed_texture_regions[4];
    u32 next_texture_region;
    u32 next_indexed_texture_region;
    GXPaletteRegion palette_regions[20];
    GXTextureRegion *(*texture_region_callback)(void *, u32);
    GXPaletteRegion *(*palette_region_callback)(u32);
    u32 normal_type;
    u8 has_normals;
    u8 has_binormals;
    u32 projection_type;
    f32 projection_matrix[6];
} GXData;

extern GXData * const gx;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

void fn_80251F8C(f32 matrix[4][4], GXProjectionType type) {
    u32 register_value;

    gx->projection_type = type;
    gx->projection_matrix[0] = matrix[0][0];
    gx->projection_matrix[2] = matrix[1][1];
    gx->projection_matrix[4] = matrix[2][2];
    gx->projection_matrix[5] = matrix[2][3];
    if (type == GX_ORTHOGRAPHIC) {
        gx->projection_matrix[1] = matrix[0][3];
        gx->projection_matrix[3] = matrix[1][3];
    } else {
        gx->projection_matrix[1] = matrix[0][2];
        gx->projection_matrix[3] = matrix[1][2];
    }

    register_value = 0x00061020;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = register_value;
    GXWGFifo.f32 = gx->projection_matrix[0];
    GXWGFifo.f32 = gx->projection_matrix[1];
    GXWGFifo.f32 = gx->projection_matrix[2];
    GXWGFifo.f32 = gx->projection_matrix[3];
    GXWGFifo.f32 = gx->projection_matrix[4];
    GXWGFifo.f32 = gx->projection_matrix[5];
    GXWGFifo.u32 = gx->projection_type;
    gx->bp_sent = 1;
}
