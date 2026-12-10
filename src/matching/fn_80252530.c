typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXPerf0 {
    GX_PERF0_VERTICES,
    GX_PERF0_CLIP_VTX,
    GX_PERF0_CLIP_CLKS,
    GX_PERF0_XF_WAIT_IN,
    GX_PERF0_XF_WAIT_OUT,
    GX_PERF0_XF_XFRM_CLKS,
    GX_PERF0_XF_LIT_CLKS,
    GX_PERF0_XF_BOT_CLKS,
    GX_PERF0_XF_REGLD_CLKS,
    GX_PERF0_XF_REGRD_CLKS,
    GX_PERF0_CLIP_RATIO,
    GX_PERF0_TRIANGLES,
    GX_PERF0_TRIANGLES_CULLED,
    GX_PERF0_TRIANGLES_PASSED,
    GX_PERF0_TRIANGLES_SCISSORED,
    GX_PERF0_TRIANGLES_0TEX,
    GX_PERF0_TRIANGLES_1TEX,
    GX_PERF0_TRIANGLES_2TEX,
    GX_PERF0_TRIANGLES_3TEX,
    GX_PERF0_TRIANGLES_4TEX,
    GX_PERF0_TRIANGLES_5TEX,
    GX_PERF0_TRIANGLES_6TEX,
    GX_PERF0_TRIANGLES_7TEX,
    GX_PERF0_TRIANGLES_8TEX,
    GX_PERF0_TRIANGLES_0CLR,
    GX_PERF0_TRIANGLES_1CLR,
    GX_PERF0_TRIANGLES_2CLR,
    GX_PERF0_QUAD_0CVG,
    GX_PERF0_QUAD_NON0CVG,
    GX_PERF0_QUAD_1CVG,
    GX_PERF0_QUAD_2CVG,
    GX_PERF0_QUAD_3CVG,
    GX_PERF0_QUAD_4CVG,
    GX_PERF0_AVG_QUAD_CNT,
    GX_PERF0_CLOCKS,
    GX_PERF0_NONE
} GXPerf0;

typedef enum GXPerf1 {
    GX_PERF1_TEXELS,
    GX_PERF1_TX_IDLE,
    GX_PERF1_TX_REGS,
    GX_PERF1_TX_MEMSTALL,
    GX_PERF1_TC_CHECK1_2,
    GX_PERF1_TC_CHECK3_4,
    GX_PERF1_TC_CHECK5_6,
    GX_PERF1_TC_CHECK7_8,
    GX_PERF1_TC_MISS,
    GX_PERF1_VC_ELEMQ_FULL,
    GX_PERF1_VC_MISSQ_FULL,
    GX_PERF1_VC_MEMREQ_FULL,
    GX_PERF1_VC_STATUS7,
    GX_PERF1_VC_MISSREP_FULL,
    GX_PERF1_VC_STREAMBUF_LOW,
    GX_PERF1_VC_ALL_STALLS,
    GX_PERF1_VERTICES,
    GX_PERF1_FIFO_REQ,
    GX_PERF1_CALL_REQ,
    GX_PERF1_VC_MISS_REQ,
    GX_PERF1_CP_ALL_REQ,
    GX_PERF1_CLOCKS,
    GX_PERF1_NONE
} GXPerf1;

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
    GXPerf0 performance_0;
    GXPerf1 performance_1;
    u32 performance_selection;
    u8 in_display_list;
    u8 save_display_list_context;
    u8 dirty_vertex_attributes;
    u32 dirty_state;
} GXData;

extern GXData * const gx;
extern volatile u16 *__cpReg;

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

#define GX_WRITE_XF_REG(address, value) \
    do { \
        GXWGFifo.u8 = 0x10; \
        GXWGFifo.u32 = 0x1000 + (address); \
        GXWGFifo.u32 = (value); \
    } while (0)

#define GX_WRITE_CP_REG(address, value) \
    do { \
        GXWGFifo.u8 = 0x08; \
        GXWGFifo.u8 = (address); \
        GXWGFifo.u32 = (value); \
    } while (0)

void fn_80252530(GXPerf0 performance_0, GXPerf1 performance_1) {
    u32 reg;

    switch (gx->performance_0) {
    case GX_PERF0_VERTICES:
    case GX_PERF0_CLIP_VTX:
    case GX_PERF0_CLIP_CLKS:
    case GX_PERF0_XF_WAIT_IN:
    case GX_PERF0_XF_WAIT_OUT:
    case GX_PERF0_XF_XFRM_CLKS:
    case GX_PERF0_XF_LIT_CLKS:
    case GX_PERF0_XF_BOT_CLKS:
    case GX_PERF0_XF_REGLD_CLKS:
    case GX_PERF0_XF_REGRD_CLKS:
    case GX_PERF0_CLIP_RATIO:
    case GX_PERF0_CLOCKS:
        reg = 0;
        GX_WRITE_XF_REG(6, reg);
        break;
    case GX_PERF0_TRIANGLES:
    case GX_PERF0_TRIANGLES_CULLED:
    case GX_PERF0_TRIANGLES_PASSED:
    case GX_PERF0_TRIANGLES_SCISSORED:
    case GX_PERF0_TRIANGLES_0TEX:
    case GX_PERF0_TRIANGLES_1TEX:
    case GX_PERF0_TRIANGLES_2TEX:
    case GX_PERF0_TRIANGLES_3TEX:
    case GX_PERF0_TRIANGLES_4TEX:
    case GX_PERF0_TRIANGLES_5TEX:
    case GX_PERF0_TRIANGLES_6TEX:
    case GX_PERF0_TRIANGLES_7TEX:
    case GX_PERF0_TRIANGLES_8TEX:
    case GX_PERF0_TRIANGLES_0CLR:
    case GX_PERF0_TRIANGLES_1CLR:
    case GX_PERF0_TRIANGLES_2CLR:
        reg = 0x23000000;
        GX_WRITE_BP_REG(reg);
        break;
    case GX_PERF0_QUAD_0CVG:
    case GX_PERF0_QUAD_NON0CVG:
    case GX_PERF0_QUAD_1CVG:
    case GX_PERF0_QUAD_2CVG:
    case GX_PERF0_QUAD_3CVG:
    case GX_PERF0_QUAD_4CVG:
    case GX_PERF0_AVG_QUAD_CNT:
        reg = 0x24000000;
        GX_WRITE_BP_REG(reg);
        break;
    case GX_PERF0_NONE:
    default:
        break;
    }

    switch (gx->performance_1) {
    case GX_PERF1_TEXELS:
    case GX_PERF1_TX_IDLE:
    case GX_PERF1_TX_REGS:
    case GX_PERF1_TX_MEMSTALL:
    case GX_PERF1_TC_CHECK1_2:
    case GX_PERF1_TC_CHECK3_4:
    case GX_PERF1_TC_CHECK5_6:
    case GX_PERF1_TC_CHECK7_8:
    case GX_PERF1_TC_MISS:
    case GX_PERF1_CLOCKS:
        reg = 0x67000000;
        GX_WRITE_BP_REG(reg);
        break;
    case GX_PERF1_VC_ELEMQ_FULL:
    case GX_PERF1_VC_MISSQ_FULL:
    case GX_PERF1_VC_MEMREQ_FULL:
    case GX_PERF1_VC_STATUS7:
    case GX_PERF1_VC_MISSREP_FULL:
    case GX_PERF1_VC_STREAMBUF_LOW:
    case GX_PERF1_VC_ALL_STALLS:
    case GX_PERF1_VERTICES:
        SET_REG_FIELD(gx->performance_selection, 4, 4, 0);
        GX_WRITE_CP_REG(0x20, gx->performance_selection);
        break;
    case GX_PERF1_FIFO_REQ:
    case GX_PERF1_CALL_REQ:
    case GX_PERF1_VC_MISS_REQ:
    case GX_PERF1_CP_ALL_REQ:
        reg = 0;
        __cpReg[3] = reg;
        break;
    case GX_PERF1_NONE:
    default:
        break;
    }

    gx->performance_0 = performance_0;
    switch (gx->performance_0) {
    case GX_PERF0_VERTICES: reg = 0x273; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_CLIP_VTX: reg = 0x14A; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_CLIP_CLKS: reg = 0x16B; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_XF_WAIT_IN: reg = 0x84; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_XF_WAIT_OUT: reg = 0xC6; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_XF_XFRM_CLKS: reg = 0x210; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_XF_LIT_CLKS: reg = 0x252; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_XF_BOT_CLKS: reg = 0x231; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_XF_REGLD_CLKS: reg = 0x1AD; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_XF_REGRD_CLKS: reg = 0x1CE; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_CLOCKS: reg = 0x21; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_CLIP_RATIO: reg = 0x153; GX_WRITE_XF_REG(6, reg); break;
    case GX_PERF0_TRIANGLES: reg = 0x2300AE7F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_CULLED: reg = 0x23008E7F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_PASSED: reg = 0x23009E7F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_SCISSORED: reg = 0x23001E7F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_0TEX: reg = 0x2300AC3F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_1TEX: reg = 0x2300AC7F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_2TEX: reg = 0x2300ACBF; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_3TEX: reg = 0x2300ACFF; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_4TEX: reg = 0x2300AD3F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_5TEX: reg = 0x2300AD7F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_6TEX: reg = 0x2300ADBF; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_7TEX: reg = 0x2300ADFF; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_8TEX: reg = 0x2300AE3F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_0CLR: reg = 0x2300A27F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_1CLR: reg = 0x2300A67F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_TRIANGLES_2CLR: reg = 0x2300AA7F; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_QUAD_0CVG: reg = 0x2402C0C6; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_QUAD_NON0CVG: reg = 0x2402C16B; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_QUAD_1CVG: reg = 0x2402C0E7; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_QUAD_2CVG: reg = 0x2402C108; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_QUAD_3CVG: reg = 0x2402C129; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_QUAD_4CVG: reg = 0x2402C14A; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_AVG_QUAD_CNT: reg = 0x2402C1AD; GX_WRITE_BP_REG(reg); break;
    case GX_PERF0_NONE:
    default:
        break;
    }

    gx->performance_1 = performance_1;
    switch (gx->performance_1) {
    case GX_PERF1_TEXELS: reg = 0x67000042; GX_WRITE_BP_REG(reg); break;
    case GX_PERF1_TX_IDLE: reg = 0x67000084; GX_WRITE_BP_REG(reg); break;
    case GX_PERF1_TX_REGS: reg = 0x67000063; GX_WRITE_BP_REG(reg); break;
    case GX_PERF1_TX_MEMSTALL: reg = 0x67000129; GX_WRITE_BP_REG(reg); break;
    case GX_PERF1_TC_MISS: reg = 0x67000252; GX_WRITE_BP_REG(reg); break;
    case GX_PERF1_CLOCKS: reg = 0x67000021; GX_WRITE_BP_REG(reg); break;
    case GX_PERF1_TC_CHECK1_2: reg = 0x6700014B; GX_WRITE_BP_REG(reg); break;
    case GX_PERF1_TC_CHECK3_4: reg = 0x6700018D; GX_WRITE_BP_REG(reg); break;
    case GX_PERF1_TC_CHECK5_6: reg = 0x670001CF; GX_WRITE_BP_REG(reg); break;
    case GX_PERF1_TC_CHECK7_8: reg = 0x67000211; GX_WRITE_BP_REG(reg); break;
    case GX_PERF1_VC_ELEMQ_FULL:
        SET_REG_FIELD(gx->performance_selection, 4, 4, 2);
        GX_WRITE_CP_REG(0x20, gx->performance_selection);
        break;
    case GX_PERF1_VC_MISSQ_FULL:
        SET_REG_FIELD(gx->performance_selection, 4, 4, 3);
        GX_WRITE_CP_REG(0x20, gx->performance_selection);
        break;
    case GX_PERF1_VC_MEMREQ_FULL:
        SET_REG_FIELD(gx->performance_selection, 4, 4, 4);
        GX_WRITE_CP_REG(0x20, gx->performance_selection);
        break;
    case GX_PERF1_VC_STATUS7:
        SET_REG_FIELD(gx->performance_selection, 4, 4, 5);
        GX_WRITE_CP_REG(0x20, gx->performance_selection);
        break;
    case GX_PERF1_VC_MISSREP_FULL:
        SET_REG_FIELD(gx->performance_selection, 4, 4, 6);
        GX_WRITE_CP_REG(0x20, gx->performance_selection);
        break;
    case GX_PERF1_VC_STREAMBUF_LOW:
        SET_REG_FIELD(gx->performance_selection, 4, 4, 7);
        GX_WRITE_CP_REG(0x20, gx->performance_selection);
        break;
    case GX_PERF1_VC_ALL_STALLS:
        SET_REG_FIELD(gx->performance_selection, 4, 4, 9);
        GX_WRITE_CP_REG(0x20, gx->performance_selection);
        break;
    case GX_PERF1_VERTICES:
        SET_REG_FIELD(gx->performance_selection, 4, 4, 8);
        GX_WRITE_CP_REG(0x20, gx->performance_selection);
        break;
    case GX_PERF1_FIFO_REQ: reg = 2; __cpReg[3] = reg; break;
    case GX_PERF1_CALL_REQ: reg = 3; __cpReg[3] = reg; break;
    case GX_PERF1_VC_MISS_REQ: reg = 4; __cpReg[3] = reg; break;
    case GX_PERF1_CP_ALL_REQ: reg = 5; __cpReg[3] = reg; break;
    case GX_PERF1_NONE:
    default:
        break;
    }

    gx->bp_sent = 0;
}
