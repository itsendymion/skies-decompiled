typedef unsigned int u32;
typedef unsigned char u8;

extern u8 lbl_80302A00[];
extern u8 lbl_8031693C[];
extern u8 lbl_80346A80[];
extern u8 heap_arena_end_retail[];
extern u8 lbl_8034D460[];
extern u8 lbl_8034D484[];
extern u8 *static_clear_cursor;
extern u32 static_band_clear_count;

void boot_clear_static_data_band(void) {
    static_clear_cursor = lbl_80302A00;
    static_band_clear_count = lbl_8031693C - lbl_80302A00;
    while (static_band_clear_count-- != 0) {
        *static_clear_cursor++ = 0;
    }

    static_clear_cursor = lbl_80346A80;
    static_band_clear_count = heap_arena_end_retail - lbl_80346A80;
    while (static_band_clear_count-- != 0) {
        *static_clear_cursor++ = 0;
    }

    static_clear_cursor = lbl_8034D460;
    static_band_clear_count = lbl_8034D484 - lbl_8034D460;
    while (static_band_clear_count-- != 0) {
        *static_clear_cursor++ = 0;
    }
}
