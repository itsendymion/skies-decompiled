typedef unsigned short u16;
typedef signed int s32;

/* Digit glyph code tables for the ones, tens, hundreds and thousands place;
 * translation-unit-local in retail (one section base). */
static u16 ground_attribute_ones_codes[10] = {
    0x0000, 0x6800, 0x7800, 0x1800, 0x1400, 0x0100, 0x1200, 0x1300, 0x0000, 0x0000,
};
static u16 lbl_802F8A34[12] = {
    0x0000, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x0000, 0x0000,
};
static u16 lbl_802F8A4C[8] = {
    0x0000, 0x0010, 0x0020, 0x0030, 0x0040, 0x0050, 0x0060, 0x0000,
};
static u16 lbl_802F8A5C[14] = {
    0x0000, 0x8000, 0x8200, 0x8400, 0x8600, 0x8800, 0x8A00, 0x8C00, 0x8E00, 0x9000,
    0x0000, 0x0000, 0x0000, 0x0000,
};

s32 ground_attribute_code_from_decimal(u16 value)
{
    s32 result;

    result = ground_attribute_ones_codes[value % 10];
    if (value / 10 == 0) {
        return result;
    }
    result |= lbl_802F8A34[(value / 10) % 10];
    if (value / 100 == 0) {
        return result;
    }
    result |= lbl_802F8A4C[(value / 100) % 10];
    if (value / 1000 == 0) {
        return result;
    }
    result += lbl_802F8A5C[(value / 1000) % 10];
    return result;
}
