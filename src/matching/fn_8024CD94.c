typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct GXData {
    u8 pad_000[0x14];
    u32 vertex_descriptor_low;
    u32 vertex_descriptor_high;
    u8 pad_01C[0x3FC];
    u32 normal_type;
    u8 has_normals;
    u8 has_binormals;
    u8 pad_41E[0xD6];
    u32 dirty_flags;
} GXData;

extern GXData * const gx;

void fn_8024CD94(u32 attr, s32 type) {
    switch (attr) {
    case 0:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~1U) | type;
        break;
    case 1:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~2U) | (type << 1);
        break;
    case 2:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~4U) | (type << 2);
        break;
    case 3:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~8U) | (type << 3);
        break;
    case 4:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~0x10U) | (type << 4);
        break;
    case 5:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~0x20U) | (type << 5);
        break;
    case 6:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~0x40U) | (type << 6);
        break;
    case 7:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~0x80U) | (type << 7);
        break;
    case 8:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~0x100U) | (type << 8);
        break;
    case 9:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~0x600U) | (type << 9);
        break;
    case 10:
        if (type != 0) {
            gx->has_normals = 1;
            gx->has_binormals = 0;
            gx->normal_type = type;
        } else {
            gx->has_normals = 0;
        }
        break;
    case 25:
        if (type != 0) {
            gx->has_binormals = 1;
            gx->has_normals = 0;
            gx->normal_type = type;
        } else {
            gx->has_binormals = 0;
        }
        break;
    case 11:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~0x6000U) | (type << 13);
        break;
    case 12:
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~0x18000U) | (type << 15);
        break;
    case 13:
        gx->vertex_descriptor_high = (gx->vertex_descriptor_high & ~3U) | type;
        break;
    case 14:
        gx->vertex_descriptor_high = (gx->vertex_descriptor_high & ~0xCU) | (type << 2);
        break;
    case 15:
        gx->vertex_descriptor_high = (gx->vertex_descriptor_high & ~0x30U) | (type << 4);
        break;
    case 16:
        gx->vertex_descriptor_high = (gx->vertex_descriptor_high & ~0xC0U) | (type << 6);
        break;
    case 17:
        gx->vertex_descriptor_high = (gx->vertex_descriptor_high & ~0x300U) | (type << 8);
        break;
    case 18:
        gx->vertex_descriptor_high = (gx->vertex_descriptor_high & ~0xC00U) | (type << 10);
        break;
    case 19:
        gx->vertex_descriptor_high = (gx->vertex_descriptor_high & ~0x3000U) | (type << 12);
        break;
    case 20:
        gx->vertex_descriptor_high = (gx->vertex_descriptor_high & ~0xC000U) | (type << 14);
        break;
    case 21:
    case 22:
    case 23:
    case 24:
        break;
    }

    if (gx->has_normals || gx->has_binormals) {
        gx->vertex_descriptor_low = (gx->vertex_descriptor_low & ~0x1800U) | (gx->normal_type << 11);
    } else {
        gx->vertex_descriptor_low = gx->vertex_descriptor_low & ~0x1800U;
    }
    gx->dirty_flags |= 8;
}
