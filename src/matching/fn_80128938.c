typedef unsigned char u8;
typedef signed char s8;
typedef float f32;

typedef struct OutputRow {
    u8 kind;
    u8 unknown_01;
    u8 values[12];
} OutputRow;

/* Row configuration filled by the ship_selector_resource_record_init initializer family. Twelve 14-byte
 * rows fit below 0xAC (the byte fields ship_selector_config_init_five_rows writes); the field meanings are
 * not yet recovered, so offsets name them. */
typedef struct ShipSelectorConfigInitTwoRowsObject {
    OutputRow rows[12];
    u8 unknown_A8[4];
    u8 value_AC;
    u8 value_AD;
    u8 unknown_AE[2];
    f32 value_B0;
    f32 value_B4;
    f32 unknown_B8;
    f32 value_BC;
    f32 value_C0;
    f32 value_C4;
} ShipSelectorConfigInitTwoRowsObject;

extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;
extern const f32 lbl_8034A36C;
extern const f32 lbl_8034A370;

/* Two-row configuration initializer. The value tables are local brace-initialised
 * byte arrays (CW copies their .sdata2 images at 0x8034A2B0/B4/B8). Retail copies
 * seven bytes from each three-byte array: row0[3..6] read uninitialised stack
 * bytes and row1[3..6] read one uninitialised byte plus row0[0..2]. This
 * out-of-bounds read is recovered retail behaviour, not safe C. */
int ship_selector_config_init_two_rows(ShipSelectorConfigInitTwoRowsObject *object)
{
    u8 kinds[2] = { 0x00, 0x01 };
    u8 row0[3] = { 0x01, 0x33, 0x00 };
    u8 row1[3] = { 0x00, 0x32, 0x01 };
    s8 i;

    for (i = 0; i < 2; i++) {
        object->rows[i].kind = kinds[i];
    }
    for (i = 0; i < 7; i++) {
        object->rows[0].values[i] = row0[i];
    }
    for (i = 0; i < 7; i++) {
        object->rows[1].values[i] = row1[i];
    }
    object->value_B0 = lbl_8034A35C;
    object->value_B4 = lbl_8034A360;
    object->value_BC = lbl_8034A364;
    object->value_C0 = lbl_8034A368;
    object->value_C4 = lbl_8034A368;
    /* Retail overwrites the shared C0/C4 defaults immediately. */
    object->value_C0 = lbl_8034A36C;
    object->value_C4 = lbl_8034A370;
    return 2;
}
