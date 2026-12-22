typedef signed short s16;

extern char battle_row_flag_masks[];
extern int fn_8025CB24(char *out, char *format, ...);
extern void debug_print_compiled_out(char *format, ...);
extern s16 battle_action_id_range_group(s16 value);

int battle_character_model_name_format(char *out, s16 value, s16 mode) {
    char *strings = battle_row_flag_masks;

    if (mode < 4) {
        fn_8025CB24(out, strings + 0x78, value);
    } else {
        if (value < 0) {
            debug_print_compiled_out(strings + 0x84, value);
        }
        if (value < 0x80) {
            fn_8025CB24(out, strings + 0xA0, value);
        } else {
            s16 mapped = battle_action_id_range_group(value);
            fn_8025CB24(out, strings + 0xAC, mapped - 0x80);
        }
    }
    return 1;
}
