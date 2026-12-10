typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef u8 GXBool;

typedef struct GXFogAdjTable {
    u16 adjustment[10];
} GXFogAdjTable;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
} GXData;

extern GXData *gx;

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

void fn_80251958(
    GXBool enable,
    u16 center,
    GXFogAdjTable *table
) {
    u32 index;
    u32 range_adjustment;
    u32 range_center;

    if (enable) {
        for (index = 0; index < 10; index += 2) {
            range_adjustment = 0;
            SET_REG_FIELD(
                range_adjustment, 12, 0, table->adjustment[index]);
            SET_REG_FIELD(
                range_adjustment, 12, 12, table->adjustment[index + 1]);
            SET_REG_FIELD(
                range_adjustment, 8, 24, (index >> 1) + 0xE9);
            GX_WRITE_BP_REG(range_adjustment);
        }
    }

    range_center = 0;
    SET_REG_FIELD(range_center, 10, 0, center + 342);
    SET_REG_FIELD(range_center, 1, 10, enable);
    SET_REG_FIELD(range_center, 8, 24, 0xE8);
    GX_WRITE_BP_REG(range_center);
    gx->bp_sent = 0;
}
