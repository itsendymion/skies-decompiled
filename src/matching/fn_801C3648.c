typedef float f32;
typedef unsigned char u8;

typedef struct PanelRecordUpdateCornersRecord {
    u8 pad0[0x4];
    f32 x;
    f32 y;
    u8 padc[0x10];
    f32 half_width;
    f32 half_height;
    f32 right_a;
    f32 top;
    f32 right_b;
    f32 bottom;
} PanelRecordUpdateCornersRecord;

/*
 * Computes the two right-hand corners of a box from its centre (+0x04/+0x08)
 * and half-extents (+0x1C/+0x20): (x + hw, y - hh) and (x + hw, y + hh).
 */
void panel_record_update_corners(PanelRecordUpdateCornersRecord *arg0) {
    arg0->right_a = arg0->x + arg0->half_width;
    arg0->top = arg0->y - arg0->half_height;
    arg0->right_b = arg0->x + arg0->half_width;
    arg0->bottom = arg0->y + arg0->half_height;
}
