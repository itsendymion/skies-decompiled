typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ShipCellsMarkAngularSpanBar {
    char pad_00[0x14];
    u8 cells_14[0x80];
    char pad_94[0x0C];
    s32 minimum_A0;
    s32 maximum_A4;
} ShipCellsMarkAngularSpanBar;

/* Marks the cells covered by an angular span and widens the tracked range. */
void ship_cells_mark_angular_span(ShipCellsMarkAngularSpanBar *bar, u16 angle, s32 upper_base, s32 lower_base,
                 s32 low, s32 high, s32 upper_offset, s32 lower_offset)
{
    s32 delta = angle;
    s32 left;
    s32 right;
    s32 i;
    s32 floor;
    s32 ceiling;
    s32 upper;
    s32 lower;
    s32 maximum;

    if (delta >= 0x8000) {
        delta = -(0x10000 - delta);
    }
    upper = (delta + upper_base + upper_offset + 0x7F) / 512;
    lower = (delta + lower_base + lower_offset - 0x7F) / 512;
    left = upper < 0x3F ? upper : 0x3F;
    right = -0x3F;
    if (lower > -0x3F) {
        right = lower;
    }
    left += 0x40;
    right += 0x40;
    for (i = right; i <= left; i++) {
        bar->cells_14[i] = 1;
    }

    floor = -0x3FFF;
    if (low > -0x3FFF) {
        floor = low;
    }
    ceiling = high < 0x3FFF ? high : 0x3FFF;
    maximum = bar->maximum_A4;
    if (maximum > ceiling) {
        ceiling = maximum;
    }
    bar->maximum_A4 = ceiling;
    if (bar->minimum_A0 < floor) {
        floor = bar->minimum_A0;
    }
    bar->minimum_A0 = floor;
}
