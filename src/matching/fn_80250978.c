typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
    u32 active_texture_maps;
} GXData;

extern GXData *gx;
extern void fn_802508C0(u32 texture_map, u32 texture_coordinate);

#define GET_REG_FIELD(reg, size, shift) \
    ((int)((reg) >> (shift)) & ((1 << (size)) - 1))

void fn_80250978(void) {
    u32 stage_count;
    u32 indirect_stage_count;
    u32 stage;
    u32 map;
    u32 texture_map;
    u32 texture_coordinate;
    u32 *texture_reference;

    if (gx->texture_coordinate_manual_enable != 0xFF) {
        stage_count = GET_REG_FIELD(gx->general_mode, 4, 10) + 1;
        indirect_stage_count =
            GET_REG_FIELD(gx->general_mode, 3, 16);
        for (stage = 0; stage < indirect_stage_count; stage++) {
            switch (stage) {
            case 0:
                texture_map =
                    GET_REG_FIELD(gx->indirect_reference, 3, 0);
                texture_coordinate =
                    GET_REG_FIELD(gx->indirect_reference, 3, 3);
                break;
            case 1:
                texture_map =
                    GET_REG_FIELD(gx->indirect_reference, 3, 6);
                texture_coordinate =
                    GET_REG_FIELD(gx->indirect_reference, 3, 9);
                break;
            case 2:
                texture_map =
                    GET_REG_FIELD(gx->indirect_reference, 3, 12);
                texture_coordinate =
                    GET_REG_FIELD(gx->indirect_reference, 3, 15);
                break;
            case 3:
                texture_map =
                    GET_REG_FIELD(gx->indirect_reference, 3, 18);
                texture_coordinate =
                    GET_REG_FIELD(gx->indirect_reference, 3, 21);
                break;
            }
            if (!(gx->texture_coordinate_manual_enable &
                  (1 << texture_coordinate))) {
                fn_802508C0(texture_map, texture_coordinate);
            }
        }
        stage = 0;
        for (stage = 0; stage < stage_count; stage++) {
            texture_reference = &gx->texture_reference[stage / 2];
            map = gx->texture_map_id[stage];
            texture_map = map & 0xFFFFFEFFU;
            if (stage & 1) {
                texture_coordinate =
                    GET_REG_FIELD(*texture_reference, 3, 15);
            } else {
                texture_coordinate =
                    GET_REG_FIELD(*texture_reference, 3, 3);
            }
            if ((texture_map != 0xFF) &&
                !(gx->texture_coordinate_manual_enable &
                  (1 << texture_coordinate)) &&
                (gx->active_texture_maps & (1 << stage))) {
                fn_802508C0(texture_map, texture_coordinate);
            }
        }
    }
}
