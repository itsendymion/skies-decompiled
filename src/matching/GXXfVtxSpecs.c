typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXTexRegion {
    u32 image_1;
    u32 image_2;
    u16 even_size;
    u16 odd_size;
    u8 mipmap_32_bit;
    u8 cached;
} GXTexRegion;

typedef struct GXTlutObj {
    u32 tlut;
    u32 load_command;
    u16 entries;
} GXTlutObj;

typedef struct GXTlutRegion {
    u32 load_command;
    GXTlutObj object;
} GXTlutRegion;

typedef struct GXData {
    u16 vertex_count_previous;
    u16 bp_sent_previous;
    u16 vertex_count;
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
    GXTexRegion texture_regions[8];
    GXTexRegion indexed_texture_regions[4];
    u32 next_texture_region;
    u32 next_indexed_texture_region;
    GXTlutRegion palette_regions[20];
    GXTexRegion *(*texture_region_callback)(void *, u32);
    GXTlutRegion *(*palette_region_callback)(u32);
    u32 normal_type;
    u8 has_normals;
    u8 has_binormals;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

#define GET_REG_FIELD(reg, size, shift) \
    ((int)((reg) >> (shift)) & ((1 << (size)) - 1))

void fn_8024CC3C(void) {
    u32 color_count = 0;
    u32 normal_count;
    u32 texture_count;
    u32 register_value;

    color_count = GET_REG_FIELD(gx->vertex_descriptor_low, 2, 13) ? 1 : 0;
    color_count += GET_REG_FIELD(gx->vertex_descriptor_low, 2, 15) ? 1 : 0;
    normal_count = gx->has_binormals ? 2 : gx->has_normals ? 1 : 0;
    texture_count = 0;
    texture_count += GET_REG_FIELD(gx->vertex_descriptor_high, 2, 0) ? 1 : 0;
    texture_count += GET_REG_FIELD(gx->vertex_descriptor_high, 2, 2) ? 1 : 0;
    texture_count += GET_REG_FIELD(gx->vertex_descriptor_high, 2, 4) ? 1 : 0;
    texture_count += GET_REG_FIELD(gx->vertex_descriptor_high, 2, 6) ? 1 : 0;
    texture_count += GET_REG_FIELD(gx->vertex_descriptor_high, 2, 8) ? 1 : 0;
    texture_count += GET_REG_FIELD(gx->vertex_descriptor_high, 2, 10) ? 1 : 0;
    texture_count += GET_REG_FIELD(gx->vertex_descriptor_high, 2, 12) ? 1 : 0;
    texture_count += GET_REG_FIELD(gx->vertex_descriptor_high, 2, 14) ? 1 : 0;
    register_value = color_count | (normal_count << 2) | (texture_count << 4);

    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x1008;
    GXWGFifo.u32 = register_value;
    gx->bp_sent_previous = 1;
}
