typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

typedef struct GXTlutObject {
    u32 texture_lookup;
    u32 load_command;
    u16 entry_count;
} GXTlutObject;

typedef struct GXTlutRegion {
    u32 load_command;
    GXTlutObject palette;
} GXTlutRegion;

typedef struct GXTextureRegion {
    u32 image_1;
    u32 image_2;
    u16 even_size;
    u16 odd_size;
    u8 mipmap_32_bit;
    u8 cached;
} GXTextureRegion;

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
    GXTlutRegion palette_regions[20];
    void *(*texture_region_callback)(void *, u32);
    GXTlutRegion *(*palette_region_callback)(u32);
} GXData;

extern GXData *gx;
extern void __GXFlushTextureState(void);

volatile PPCWGPipe GXWGFifo : 0xCC008000;

void fn_80250540(void *object, u32 palette_name) {
    GXTlutRegion *region;
    GXTlutObject *lookup = (GXTlutObject *)object;
    u32 palette_offset;

    region = gx->palette_region_callback(palette_name);
    __GXFlushTextureState();
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = lookup->load_command;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = region->load_command;
    __GXFlushTextureState();
    palette_offset = region->load_command & 0x3FF;
    lookup->texture_lookup =
        (lookup->texture_lookup & 0xFFFFFC00U) | palette_offset;
    region->palette = *lookup;
}
