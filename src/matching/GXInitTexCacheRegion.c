typedef unsigned char u8;
typedef unsigned int u32;

typedef struct GXTexRegion {
    u32 image1;
    u32 image2;
    u32 unk8;
    u8 is32bMipmap;
    u8 isCached;
} GXTexRegion;

typedef u32 GXTexCacheSize;

enum {
    GX_TEXCACHE_32K,
    GX_TEXCACHE_128K,
    GX_TEXCACHE_512K,
    GX_TEXCACHE_NONE,
};

#define SET_REG_FIELD(reg, value, size, shift) \
    (reg) = ((reg) & ~(((1u << (size)) - 1) << (shift))) | ((value) << (shift))

void GXInitTexCacheRegion(GXTexRegion *region, u8 is32bMipmap, u32 tmemEven,
                          GXTexCacheSize sizeEven, u32 tmemOdd,
                          GXTexCacheSize sizeOdd) {
    u32 widthExp2;

    switch (sizeEven) {
    case GX_TEXCACHE_32K: widthExp2 = 3; break;
    case GX_TEXCACHE_128K: widthExp2 = 4; break;
    case GX_TEXCACHE_512K: widthExp2 = 5; break;
    }

    region->image1 = 0;
    SET_REG_FIELD(region->image1, tmemEven >> 5, 15, 0);
    SET_REG_FIELD(region->image1, widthExp2, 3, 15);
    SET_REG_FIELD(region->image1, widthExp2, 3, 18);
    region->image1 &= 0xFFDFFFFF;

    switch (sizeOdd) {
    case GX_TEXCACHE_32K: widthExp2 = 3; break;
    case GX_TEXCACHE_128K: widthExp2 = 4; break;
    case GX_TEXCACHE_512K: widthExp2 = 5; break;
    case GX_TEXCACHE_NONE: widthExp2 = 0; break;
    }

    region->image2 = 0;
    SET_REG_FIELD(region->image2, tmemOdd >> 5, 15, 0);
    SET_REG_FIELD(region->image2, widthExp2, 3, 15);
    SET_REG_FIELD(region->image2, widthExp2, 3, 18);
    region->is32bMipmap = is32bMipmap;
    region->isCached = 1;
}
