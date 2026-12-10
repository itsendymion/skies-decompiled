typedef unsigned int u32;

typedef struct BridgeArgumentRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} BridgeArgumentRecord;

extern BridgeArgumentRecord main_fade_quad_colors;

void boot_store_three_words(u32 value_00, u32 value_04, u32 value_08) {
    main_fade_quad_colors.field_00 = value_00;
    main_fade_quad_colors.field_04 = value_04;
    main_fade_quad_colors.field_08 = value_08;
    main_fade_quad_colors.field_0c = value_08;
}
