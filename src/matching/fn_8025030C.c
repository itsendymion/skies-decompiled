typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

typedef struct GXTexObject {
    u32 mode_0;
    u32 mode_1;
    u32 image_0;
    u32 image_3;
    void *user_data;
    u32 format;
    u32 palette_name;
    u16 load_count;
    u8 load_format;
    u8 flags;
} GXTexObject;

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
    float projection_matrix[6];
    float viewport_left;
    float viewport_top;
    float viewport_width;
    float viewport_height;
    float viewport_near;
    float viewport_far;
    u8 field_range;
    float field_side;
    u32 texture_image_0[8];
    u32 texture_mode_0[8];
    u32 texture_map_id[16];
    u32 texture_coordinate_manual_enable;
    u32 metric_control;
    u32 performance_0;
    u32 performance_1;
    u32 performance_selection;
    u8 in_display_list;
    u8 save_display_list_context;
    u8 dirty_vertex_attributes;
    u32 dirty_state;
} GXData;

extern GXData *gx;
extern u8 lbl_80346958[8];
extern u8 lbl_80346960[8];
extern u8 lbl_80346968[8];
extern u8 lbl_80346970[8];
extern u8 lbl_80346978[8];
extern u8 lbl_80346980[8];
extern u8 lbl_80346988[8];

volatile PPCWGPipe GXWGFifo : 0xCC008000;

void fn_8025030C(void *object, void *region_object, u32 texture_map) {
    GXPaletteRegion *palette_region;
    GXTexObject *texture = (GXTexObject *)object;
    GXTextureRegion *region = (GXTextureRegion *)region_object;

    texture->mode_0 =
        (texture->mode_0 & 0x00FFFFFFU) |
        (lbl_80346958[texture_map] << 24);
    texture->mode_1 =
        (texture->mode_1 & 0x00FFFFFFU) |
        (lbl_80346960[texture_map] << 24);
    texture->image_0 =
        (texture->image_0 & 0x00FFFFFFU) |
        (lbl_80346968[texture_map] << 24);
    region->image_1 =
        (region->image_1 & 0x00FFFFFFU) |
        (lbl_80346970[texture_map] << 24);
    region->image_2 =
        (region->image_2 & 0x00FFFFFFU) |
        (lbl_80346978[texture_map] << 24);
    texture->image_3 =
        (texture->image_3 & 0x00FFFFFFU) |
        (lbl_80346980[texture_map] << 24);

    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = texture->mode_0;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = texture->mode_1;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = texture->image_0;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = region->image_1;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = region->image_2;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = texture->image_3;

    if (!(texture->flags & 2)) {
        palette_region =
            gx->palette_region_callback(texture->palette_name);
        palette_region->palette.texture_lookup =
            (palette_region->palette.texture_lookup & 0x00FFFFFFU) |
            (lbl_80346988[texture_map] << 24);
        GXWGFifo.u8 = 0x61;
        GXWGFifo.u32 = palette_region->palette.texture_lookup;
    }
    {
        GXData *data = gx;

        data->texture_image_0[texture_map] = texture->image_0;
        data->texture_mode_0[texture_map] = texture->mode_0;
        data->dirty_state |= 1;
        data->bp_sent = 0;
    }
}
