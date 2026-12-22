typedef unsigned int u32;
typedef unsigned char u8;

extern u8 battle_wheel_angles[];
extern u8 static_data_clear_end[];
extern u8 game_over_choice[];
extern u8 heap_arena_end_retail[];
extern u8 fog_off_color[];
extern u8 constants_clear_end[];
extern u8 *static_clear_cursor;
extern u32 static_band_clear_count;

void boot_clear_static_data_band(void) {
    static_clear_cursor = battle_wheel_angles;
    static_band_clear_count = static_data_clear_end - battle_wheel_angles;
    while (static_band_clear_count-- != 0) {
        *static_clear_cursor++ = 0;
    }

    static_clear_cursor = game_over_choice;
    static_band_clear_count = heap_arena_end_retail - game_over_choice;
    while (static_band_clear_count-- != 0) {
        *static_clear_cursor++ = 0;
    }

    static_clear_cursor = fog_off_color;
    static_band_clear_count = constants_clear_end - fog_off_color;
    while (static_band_clear_count-- != 0) {
        *static_clear_cursor++ = 0;
    }
}
