typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXIndTexStageID {
    GX_INDTEXSTAGE0,
    GX_INDTEXSTAGE1,
    GX_INDTEXSTAGE2,
    GX_INDTEXSTAGE3
} GXIndTexStageID;

typedef enum GXIndTexScale {
    GX_ITS_1
} GXIndTexScale;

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
} GXData;

extern GXData * const gx;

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

void fn_80250DD0(
    GXIndTexStageID indirect_stage,
    GXIndTexScale scale_s,
    GXIndTexScale scale_t
) {
    switch (indirect_stage) {
    case GX_INDTEXSTAGE0:
        SET_REG_FIELD(gx->indirect_texture_scale_0, 4, 0, scale_s);
        SET_REG_FIELD(gx->indirect_texture_scale_0, 4, 4, scale_t);
        SET_REG_FIELD(gx->indirect_texture_scale_0, 8, 24, 0x25);
        GX_WRITE_BP_REG(gx->indirect_texture_scale_0);
        break;
    case GX_INDTEXSTAGE1:
        SET_REG_FIELD(gx->indirect_texture_scale_0, 4, 8, scale_s);
        SET_REG_FIELD(gx->indirect_texture_scale_0, 4, 12, scale_t);
        SET_REG_FIELD(gx->indirect_texture_scale_0, 8, 24, 0x25);
        GX_WRITE_BP_REG(gx->indirect_texture_scale_0);
        break;
    case GX_INDTEXSTAGE2:
        SET_REG_FIELD(gx->indirect_texture_scale_1, 4, 0, scale_s);
        SET_REG_FIELD(gx->indirect_texture_scale_1, 4, 4, scale_t);
        SET_REG_FIELD(gx->indirect_texture_scale_1, 8, 24, 0x26);
        GX_WRITE_BP_REG(gx->indirect_texture_scale_1);
        break;
    case GX_INDTEXSTAGE3:
        SET_REG_FIELD(gx->indirect_texture_scale_1, 4, 8, scale_s);
        SET_REG_FIELD(gx->indirect_texture_scale_1, 4, 12, scale_t);
        SET_REG_FIELD(gx->indirect_texture_scale_1, 8, 24, 0x26);
        GX_WRITE_BP_REG(gx->indirect_texture_scale_1);
        break;
    default:
        break;
    }
    gx->bp_sent = 0;
}
