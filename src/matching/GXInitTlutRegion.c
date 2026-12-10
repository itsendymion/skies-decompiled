typedef unsigned int u32;

typedef struct GXTlutRegion {
    u32 tlut_maddr;
} GXTlutRegion;

typedef u32 GXTlutSize;

#define SET_REG_FIELD(reg, value, size, shift) \
    (reg) = ((reg) & ~(((1u << (size)) - 1) << (shift))) | ((value) << (shift))

void GXInitTlutRegion(GXTlutRegion *region, u32 tmemAddr, GXTlutSize tlutSize) {
    region->tlut_maddr = 0;
    SET_REG_FIELD(region->tlut_maddr, (tmemAddr - 0x80000) >> 9, 10, 0);
    SET_REG_FIELD(region->tlut_maddr, tlutSize, 11, 10);
    SET_REG_FIELD(region->tlut_maddr, 0x65, 8, 24);
}
