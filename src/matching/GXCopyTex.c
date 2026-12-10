typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
    u8 copy_texture_is_depth;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

extern GXData * const gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

#define SET_REG_FIELD(reg, size, shift, value) \
    ((reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | \
             ((u32)(value) << (shift)))
#define WRITE_BP(reg)       \
    do {                    \
        GXWGFifo.u8 = 0x61; \
        GXWGFifo.u32 = reg; \
    } while (0)

void fn_8024F2F0(void *destination, u8 clear)
{
    u32 reg;
    u32 temporary_pixel_engine_control;
    u32 physical_address;
    u8 change_pixel_engine_control;

    if (clear) {
        reg = gx->depth_mode;
        SET_REG_FIELD(reg, 1, 0, 1);
        SET_REG_FIELD(reg, 3, 1, 7);
        WRITE_BP(reg);

        reg = gx->color_mode_0;
        SET_REG_FIELD(reg, 1, 0, 0);
        SET_REG_FIELD(reg, 1, 1, 0);
        WRITE_BP(reg);
    }

    change_pixel_engine_control = 0;
    temporary_pixel_engine_control = gx->pixel_engine_control;
    if (gx->copy_texture_is_depth &&
        (temporary_pixel_engine_control & 7) != 3) {
        change_pixel_engine_control = 1;
        SET_REG_FIELD(temporary_pixel_engine_control, 3, 0, 3);
    }
    if ((clear || (temporary_pixel_engine_control & 7) == 3) &&
        ((temporary_pixel_engine_control >> 6) & 1) == 1) {
        change_pixel_engine_control = 1;
        SET_REG_FIELD(temporary_pixel_engine_control, 1, 6, 0);
    }
    if (change_pixel_engine_control) {
        WRITE_BP(temporary_pixel_engine_control);
    }

    WRITE_BP(gx->copy_texture_source);
    WRITE_BP(gx->copy_texture_size);
    WRITE_BP(gx->copy_texture_stride);

    physical_address = (u32)destination & 0x3FFFFFFF;
    reg = 0;
    SET_REG_FIELD(reg, 21, 0, physical_address >> 5);
    SET_REG_FIELD(reg, 8, 24, 0x4B);
    WRITE_BP(reg);

    SET_REG_FIELD(gx->copy_texture_control, 1, 11, clear);
    SET_REG_FIELD(gx->copy_texture_control, 1, 14, 0);
    SET_REG_FIELD(gx->copy_texture_control, 8, 24, 0x52);
    WRITE_BP(gx->copy_texture_control);

    if (clear) {
        WRITE_BP(gx->depth_mode);
        WRITE_BP(gx->color_mode_0);
    }
    if (change_pixel_engine_control) {
        WRITE_BP(gx->pixel_engine_control);
    }
    gx->bp_sent = 0;
}
