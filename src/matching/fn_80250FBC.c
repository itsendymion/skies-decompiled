typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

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
} GXData;

extern GXData *gx;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

#define GET_REG_FIELD(reg, size, shift) \
    ((int)((reg) >> (shift)) & ((1 << (size)) - 1))

#define SET_REG_FIELD(reg, size, shift, value) \
    do { \
        (reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | \
                ((u32)(value) << (shift)); \
    } while (0)

void fn_80250FBC(void) {
    u32 indirect_stage_count;
    u32 stage;
    u32 texture_map;
    u32 new_indirect_mask;

    new_indirect_mask = 0;
    indirect_stage_count =
        GET_REG_FIELD(gx->general_mode, 3, 16);
    for (stage = 0; stage < indirect_stage_count; stage++) {
        switch (stage) {
        case 0:
            texture_map =
                GET_REG_FIELD(gx->indirect_reference, 3, 0);
            break;
        case 1:
            texture_map =
                GET_REG_FIELD(gx->indirect_reference, 3, 6);
            break;
        case 2:
            texture_map =
                GET_REG_FIELD(gx->indirect_reference, 3, 12);
            break;
        case 3:
            texture_map =
                GET_REG_FIELD(gx->indirect_reference, 3, 18);
            break;
        }
        new_indirect_mask |= 1 << texture_map;
    }

    if ((u8)gx->bp_mask != new_indirect_mask) {
        SET_REG_FIELD(gx->bp_mask, 8, 0, new_indirect_mask);
        GXWGFifo.u8 = 0x61;
        GXWGFifo.u32 = gx->bp_mask;
        gx->bp_sent = 0;
    }
}
