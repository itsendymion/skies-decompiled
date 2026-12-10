typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXTevStageID {
    GX_TEVSTAGE0
} GXTevStageID;

typedef enum GXTexCoordID {
    GX_TEXCOORD0,
    GX_TEXCOORD1,
    GX_TEXCOORD2,
    GX_TEXCOORD3,
    GX_TEXCOORD4,
    GX_TEXCOORD5,
    GX_TEXCOORD6,
    GX_TEXCOORD7,
    GX_MAX_TEXCOORD
} GXTexCoordID;

typedef enum GXTexMapID {
    GX_TEXMAP0,
    GX_TEXMAP1,
    GX_TEXMAP2,
    GX_TEXMAP3,
    GX_TEXMAP4,
    GX_TEXMAP5,
    GX_TEXMAP6,
    GX_TEXMAP7,
    GX_MAX_TEXMAP,
    GX_TEXMAP_DISABLE = 0x100,
    GX_TEXMAP_NULL = 0xff
} GXTexMapID;

typedef enum GXChannelID {
    GX_COLOR0,
    GX_COLOR1,
    GX_ALPHA0,
    GX_ALPHA1,
    GX_COLOR0A0,
    GX_COLOR1A1,
    GX_COLOR_ZERO,
    GX_ALPHA_BUMP,
    GX_ALPHA_BUMPN,
    GX_COLOR_NULL = 0xff
} GXChannelID;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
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
    u32 texture_coordinate_valid_mask;
    u32 performance_0;
    u32 performance_1;
    u32 performance_selection;
    u8 in_display_list;
    u8 save_display_list_context;
    u8 dirty_vertex_attributes;
    u32 dirty_state;
} GXData;

extern GXData * const gx;
extern u32 lbl_802FBBB8[10];

volatile PPCWGPipe GXWGFifo : 0xCC008000;

#define SET_REG_FIELD(reg, size, shift, value) \
    do { \
        (reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | \
                ((u32)(value) << (shift)); \
    } while (0)

#define GX_WRITE_BP_REG(value) \
    do { \
        GXWGFifo.u8 = 0x61; \
        GXWGFifo.u32 = (value); \
        (void)0; \
    } while (0)

void fn_802515A0(
    GXTevStageID stage,
    GXTexCoordID coordinate,
    GXTexMapID texture_map,
    GXChannelID color_channel
) {
    u32 *texture_reference;
    u32 map;
    u32 coordinate_index;

    texture_reference = &gx->texture_reference[stage / 2];
    gx->texture_map_id[stage] = texture_map;

    map = texture_map & ~GX_TEXMAP_DISABLE;
    map = map >= GX_MAX_TEXMAP ? GX_TEXMAP0 : map;
    if (coordinate >= GX_MAX_TEXCOORD) {
        u32 valid_mask = gx->texture_coordinate_valid_mask;
        gx->texture_coordinate_valid_mask =
            valid_mask & ~(1 << stage);
        coordinate_index = GX_TEXCOORD0;
    } else {
        u32 valid_mask = gx->texture_coordinate_valid_mask;
        gx->texture_coordinate_valid_mask =
            valid_mask | (1 << stage);
        coordinate_index = coordinate;
    }

    if (stage & 1) {
        SET_REG_FIELD(*texture_reference, 3, 12, map);
        SET_REG_FIELD(*texture_reference, 3, 15, coordinate_index);
        SET_REG_FIELD(
            *texture_reference,
            3,
            19,
            color_channel == GX_COLOR_NULL
                ? 7
                : lbl_802FBBB8[color_channel]);
        SET_REG_FIELD(
            *texture_reference,
            1,
            18,
            texture_map != GX_TEXMAP_NULL &&
                !(texture_map & GX_TEXMAP_DISABLE));
    } else {
        SET_REG_FIELD(*texture_reference, 3, 0, map);
        SET_REG_FIELD(*texture_reference, 3, 3, coordinate_index);
        SET_REG_FIELD(
            *texture_reference,
            3,
            7,
            color_channel == GX_COLOR_NULL
                ? 7
                : lbl_802FBBB8[color_channel]);
        SET_REG_FIELD(
            *texture_reference,
            1,
            6,
            texture_map != GX_TEXMAP_NULL &&
                !(texture_map & GX_TEXMAP_DISABLE));
    }

    GX_WRITE_BP_REG(*texture_reference);
    gx->bp_sent = 0;
    gx->dirty_state |= 1;
}
