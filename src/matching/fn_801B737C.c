typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct MenuDrawEightEntryColumnFlags {
    u32 pad_00;
    u32 flags_04;
    u8 pad_08[0x10];
    u32 flags_18;
    u32 flags_1C;
    u8 pad_20[0x10];
    u32 flags_30;
    u8 pad_34[0x134];
    u32 flags_168;
    u32 pad_16C;
    u32 flags_170;
} MenuDrawEightEntryColumnFlags;

typedef struct MenuDrawEightEntryColumnOptions {
    u8 pad_00[0x64];
    s8 seen_64[5];
    s8 level_69;
} MenuDrawEightEntryColumnOptions;

typedef struct MenuDrawEightEntryColumnPosition {
    f32 pad_00;
    f32 x_04;
    f32 y_08;
} MenuDrawEightEntryColumnPosition;

typedef struct MenuDrawEightEntryColumnMenu {
    u8 pad_00[0x28];
    MenuDrawEightEntryColumnPosition *position_28;
} MenuDrawEightEntryColumnMenu;

extern MenuDrawEightEntryColumnFlags event_flag_bits;
extern MenuDrawEightEntryColumnOptions script_byte_variables;
extern const char *wanted_names[];
extern const char wanted_unnamed_text[];
extern const char wanted_blank_name_text[];
extern const f32 lbl_8034B8D8;
extern const f32 lbl_8034B8DC;

extern char *fn_8025F120(char *destination, const char *source);
extern void text_style_set_colour(s32 color);
extern void text_queue_at_position(s32 x, s32 y, const char *text);

void menu_draw_eight_entry_column(MenuDrawEightEntryColumnMenu *menu)
{
    char name[0x20];
    s32 i;
    s32 enabled;

    for (i = 0; i < 8; i++) {
        enabled = 0;
        switch (i) {
        case 0:
            fn_8025F120(name, wanted_names[i]);
            enabled = 1;
            break;
        case 1:
            if (event_flag_bits.flags_04 & 0x10000000) {
                fn_8025F120(name, wanted_names[i]);
                enabled = 1;
            }
            break;
        case 2:
            if (event_flag_bits.flags_18 & 0x100) {
                fn_8025F120(name, wanted_names[i]);
                enabled = 1;
            }
            break;
        case 3:
            if (event_flag_bits.flags_1C & 0x04000000) {
                fn_8025F120(name, wanted_names[i]);
                enabled = 1;
            }
            break;
        case 4:
            if (event_flag_bits.flags_168 & 0x40000000) {
                fn_8025F120(name, wanted_names[i]);
                enabled = 1;
            }
            break;
        case 5:
            if ((event_flag_bits.flags_30 & 0x10000) || script_byte_variables.level_69 > 0) {
                enabled = 1;
                if (script_byte_variables.level_69 > 1) {
                    fn_8025F120(name, wanted_unnamed_text);
                } else {
                    fn_8025F120(name, wanted_names[i]);
                }
            }
            break;
        case 6:
            if (event_flag_bits.flags_170 & 0x80) {
                fn_8025F120(name, wanted_names[i]);
                enabled = 1;
            }
            break;
        case 7:
            if (event_flag_bits.flags_30 & 0x01000000) {
                fn_8025F120(name, wanted_names[i]);
                enabled = 1;
            }
            break;
        }
        if (enabled == 0) {
            text_style_set_colour(0x40201008);
            text_queue_at_position((s32)(lbl_8034B8DC + menu->position_28->x_04),
                        (s32)((lbl_8034B8D8 + menu->position_28->y_08) + (f32)(i * 0x18)), wanted_blank_name_text);
            text_style_set_colour(0xFF201008);
        } else {
            text_queue_at_position((s32)(lbl_8034B8DC + menu->position_28->x_04),
                        (s32)((lbl_8034B8D8 + menu->position_28->y_08) + (f32)(i * 0x18)), name);
        }
        if (script_byte_variables.seen_64[i] == 0 && enabled == 1) {
            script_byte_variables.seen_64[i] = 1;
        }
    }
}
