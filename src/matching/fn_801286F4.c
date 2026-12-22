typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
/* Snapshot packed table words, then expand their big-endian byte representation.
 * Natural alignment supplies unused tail bytes; only the named payload is read. */
typedef union Row5 {
    struct { u32 word; u8 last; } packed;
    u8 bytes[5];
} Row5;
typedef union Row6 {
    struct { u32 word; u16 last; } packed;
    u8 bytes[6];
} Row6;
typedef union Row8 {
    u32 words[2];
    u8 bytes[8];
} Row8;
typedef union Row10 {
    struct { u32 words[2]; u16 last; } packed;
    u8 bytes[10];
} Row10;

extern Row10 ship_selector_row_template;
extern u32 ship_selector_five_row_kinds, ship_selector_five_row1, ship_selector_five_row2;
extern u32 ship_selector_five_row3, ship_selector_five_row3_rest, ship_selector_five_row4, ship_selector_five_row4_rest;
extern u8 ship_selector_five_row_last_kind;
extern u16 ship_selector_five_row1_rest, ship_selector_five_row2_rest;
extern const f32 lbl_8034A35C, lbl_8034A360, lbl_8034A364, lbl_8034A368;

typedef struct OutputRow {
    u8 kind;
    u8 unknown_01;
    u8 values[12];
} OutputRow;

u8 ship_selector_config_init_five_rows(void *object)
{
    Row10 row0;
    Row5 kinds;
    Row6 row1;
    Row6 row2;
    Row8 row3;
    Row8 row4;
    s8 i;
    u8 *bytes = (u8 *)object;
    OutputRow *rows = (OutputRow *)object;

    kinds.packed.word = ship_selector_five_row_kinds;
    kinds.packed.last = ship_selector_five_row_last_kind;
    row0.packed.words[0] = ship_selector_row_template.packed.words[0];
    row0.packed.words[1] = ship_selector_row_template.packed.words[1];
    row0.packed.last = ship_selector_row_template.packed.last;
    row1.packed.word = ship_selector_five_row1;
    row1.packed.last = ship_selector_five_row1_rest;
    row2.packed.word = ship_selector_five_row2;
    row2.packed.last = ship_selector_five_row2_rest;
    row3.words[0] = ship_selector_five_row3;
    row3.words[1] = ship_selector_five_row3_rest;
    row4.words[0] = ship_selector_five_row4;
    row4.words[1] = ship_selector_five_row4_rest;
    for (i = 0; i < 5; i++) {
        rows[i].kind = kinds.bytes[i];
    }
    for (i = 0; i < 10; i++) {
        rows[0].values[i] = row0.bytes[i];
    }
    for (i = 0; i < 6; i++) {
        rows[1].values[i] = row1.bytes[i];
    }
    for (i = 0; i < 6; i++) {
        rows[2].values[i] = row2.bytes[i];
    }
    for (i = 0; i < 8; i++) {
        rows[3].values[i] = row3.bytes[i];
    }
    for (i = 0; i < 8; i++) {
        rows[4].values[i] = row4.bytes[i];
    }
    bytes[0xAC] = 20;
    bytes[0xAD] = 21;
    *(f32 *)(bytes + 0xB0) = lbl_8034A35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 5;
}
