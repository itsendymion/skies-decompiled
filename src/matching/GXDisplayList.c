typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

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
    u32 projection_type;
    f32 projection_matrix[6];
    f32 viewport_left;
    f32 viewport_top;
    f32 viewport_width;
    f32 viewport_height;
    f32 viewport_near;
    f32 viewport_far;
    u8 field_range;
    f32 field_side_x;
    u32 texture_image_0[8];
    u32 texture_mode_0[8];
    u32 texture_map_ids[16];
    u32 manual_texture_coordinate_scale;
    u32 tev_texture_coordinate_enable;
    u32 performance_0;
    u32 performance_1;
    u32 performance_selection;
    u8 in_display_list;
    u8 save_display_list_context;
    u8 dirty_vertex_attributes;
    u32 dirty_state;
} GXData;

typedef struct GXFifoObj {
    u8 *base;
    u8 *top;
    u32 size;
    u32 high_watermark;
    u32 low_watermark;
    void *read_pointer;
    void *write_pointer;
    s32 count;
    u8 bound_to_cpu;
    u8 bound_to_gp;
} GXFifoObj;

typedef struct GXDisplayListState {
    GXFifoObj fifo;
    GXData saved_context;
} GXDisplayListState;

extern GXData *gx;
extern volatile u32 *__piReg;

extern void *fn_8024CC24(void);
extern void fn_8024E3D8(void);
extern void fn_8024C884(GXFifoObj *fifo);
extern void fn_8024C8A4(GXFifoObj *fifo);
extern void GXSetCPUFifo(GXFifoObj *fifo);
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void *memcpy(void *destination, const void *source, u32 size);

GXDisplayListState lbl_80318B18;
volatile GXFifoObj *lbl_80347BD8;

void fn_80251D80(void *list, u32 size) {
    GXFifoObj *cpu_fifo = (GXFifoObj *)fn_8024CC24();

    if (gx->dirty_state != 0) {
        fn_8024E3D8();
    }
    if (gx->save_display_list_context != 0) {
        memcpy(&lbl_80318B18.saved_context, gx, sizeof(lbl_80318B18.saved_context));
    }

    lbl_80318B18.fifo.base = (u8 *)list;
    lbl_80318B18.fifo.top = (u8 *)list + size - 4;
    lbl_80318B18.fifo.size = size;
    lbl_80318B18.fifo.count = 0;
    lbl_80318B18.fifo.read_pointer = list;
    lbl_80318B18.fifo.write_pointer = list;
    gx->in_display_list = 1;

    fn_8024C884(cpu_fifo);
    lbl_80347BD8 = cpu_fifo;
    GXSetCPUFifo(&lbl_80318B18.fifo);
}

u32 fn_80251E48(void) {
    u32 overflow;
    u32 interrupts_enabled;
    u32 cp_enable;

    if (gx->dirty_state != 0) {
        fn_8024E3D8();
    }

    overflow = (__piReg[5] >> 26) & 1;
    fn_8024C8A4(&lbl_80318B18.fifo);
    GXSetCPUFifo((GXFifoObj *)lbl_80347BD8);

    if (gx->save_display_list_context != 0) {
        interrupts_enabled = OSDisableInterrupts();
        cp_enable = gx->cp_enable;
        memcpy(gx, &lbl_80318B18.saved_context, sizeof(*gx));
        gx->cp_enable = cp_enable;
        OSRestoreInterrupts(interrupts_enabled);
    }

    gx->in_display_list = 0;
    if (!overflow) {
        return lbl_80318B18.fifo.count;
    }
    return 0;
}
