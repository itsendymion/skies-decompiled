typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXBool {
    GX_FALSE,
    GX_TRUE
} GXBool;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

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
} GXData;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

extern void __GXFlushTextureState(void);

void fn_80251D00(GXBool field_mode, GXBool half_aspect_ratio) {
    GXData *data = gx;
    u32 register_value;

    data->line_point_size =
        (data->line_point_size & ~(1U << 22)) | (half_aspect_ratio << 22);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = data->line_point_size;
    __GXFlushTextureState();

    register_value = field_mode | 0x68000000U;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = register_value;
    __GXFlushTextureState();
}
