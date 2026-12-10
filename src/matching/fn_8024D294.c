typedef unsigned char u8;
typedef unsigned int u32;

typedef struct GXData {
    u8 pad_000[0x1C];
    u32 vat_a[8];
    u32 vat_b[8];
    u32 vat_c[8];
    u8 pad_07C[0x476];
    u8 dirty_vat;
    u8 pad_4F3;
    u32 dirty_flags;
} GXData;

extern GXData *gx;

void fn_8024D294(u32 vtxfmt, u32 attr, int cnt, u32 type, u8 frac) {
    u32 *vat_a = &gx->vat_a[vtxfmt];
    u32 *vat_b = &gx->vat_b[vtxfmt];
    u32 *vat_c = &gx->vat_c[vtxfmt];

    switch (attr) {
    case 9:
        *vat_a = (*vat_a & ~1U) | cnt;
        *vat_a = (*vat_a & ~0xEU) | (type << 1);
        *vat_a = (*vat_a & ~0x1F0U) | (frac << 4);
        break;
    case 10:
    case 25:
        *vat_a = (*vat_a & ~0x1C00U) | (type << 10);
        if (cnt == 2) {
            *vat_a = (*vat_a & ~0x200U) | 0x200U;
            *vat_a = (*vat_a & ~0x80000000U) | 0x80000000U;
        } else {
            *vat_a = (*vat_a & ~0x200U) | (cnt << 9);
            *vat_a &= ~0x80000000U;
        }
        break;
    case 11:
        *vat_a = (*vat_a & ~0x2000U) | (cnt << 13);
        *vat_a = (*vat_a & ~0x1C000U) | (type << 14);
        break;
    case 12:
        *vat_a = (*vat_a & ~0x20000U) | (cnt << 17);
        *vat_a = (*vat_a & ~0x1C0000U) | (type << 18);
        break;
    case 13:
        *vat_a = (*vat_a & ~0x200000U) | (cnt << 21);
        *vat_a = (*vat_a & ~0x1C00000U) | (type << 22);
        *vat_a = (*vat_a & ~0x3E000000U) | (frac << 25);
        break;
    case 14:
        *vat_b = (*vat_b & ~1U) | cnt;
        *vat_b = (*vat_b & ~0xEU) | (type << 1);
        *vat_b = (*vat_b & ~0x1F0U) | (frac << 4);
        break;
    case 15:
        *vat_b = (*vat_b & ~0x200U) | (cnt << 9);
        *vat_b = (*vat_b & ~0x1C00U) | (type << 10);
        *vat_b = (*vat_b & ~0x3E000U) | (frac << 13);
        break;
    case 16:
        *vat_b = (*vat_b & ~0x40000U) | (cnt << 18);
        *vat_b = (*vat_b & ~0x380000U) | (type << 19);
        *vat_b = (*vat_b & ~0x7C00000U) | (frac << 22);
        break;
    case 17:
        *vat_b = (*vat_b & ~0x8000000U) | (cnt << 27);
        *vat_b = (*vat_b & ~0x70000000U) | (type << 28);
        *vat_c = (*vat_c & ~0x1FU) | frac;
        break;
    case 18:
        *vat_c = (*vat_c & ~0x20U) | (cnt << 5);
        *vat_c = (*vat_c & ~0x1C0U) | (type << 6);
        *vat_c = (*vat_c & ~0x3E00U) | (frac << 9);
        break;
    case 19:
        *vat_c = (*vat_c & ~0x4000U) | (cnt << 14);
        *vat_c = (*vat_c & ~0x38000U) | (type << 15);
        *vat_c = (*vat_c & ~0x7C0000U) | (frac << 18);
        break;
    case 20:
        *vat_c = (*vat_c & ~0x800000U) | (cnt << 23);
        *vat_c = (*vat_c & ~0x7000000U) | (type << 24);
        *vat_c = (*vat_c & ~0xF8000000U) | (frac << 27);
        break;
    }

    {
        GXData *data = gx;
        data->dirty_flags |= 0x10;
        data->dirty_vat |= (u8)(1U << (u8)vtxfmt);
    }
}
