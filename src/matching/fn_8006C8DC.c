typedef int s32;
typedef unsigned char u8;

/* "/BCHARA/" */
extern char battle_character_loader_prefix[];
/* "/BEFF/" */
extern const char battle_loader_prefix_format;

extern u8 battle_parse_save_command_name(void *arg0, s32 *out);
extern void fn_8025CB24(void *arg0, const char *fmt, ...);

/* Writes the resource directory prefix for `arg1` into `arg0`: "/BEFF/"
   for kinds 2/3 and kind-1 names not in the 99xxxxx range, otherwise "/BCHARA/"
   (kind parsed by battle_parse_save_command_name). */
void battle_resource_directory_prefix(void *arg0, void *arg1) {
    s32 value;

    switch (battle_parse_save_command_name(arg1, &value)) {
    /* Kind 0 (M or C names) and unknown (0xFF): /BCHARA/. */
    case 0:
    default:
        fn_8025CB24(arg0, battle_character_loader_prefix);
        break;
    /* E names: value / 100000 == 99 keeps /BCHARA/. */
    case 1:
        switch (value / 100000) {
        case 99:
            goto case_one_rodata;
        default:
            goto case_one_small;
        }
    case_one_rodata:
        fn_8025CB24(arg0, battle_character_loader_prefix);
        break;
    case_one_small:
        fn_8025CB24(arg0, &battle_loader_prefix_format);
        break;
    case 2:
    case 3:
        fn_8025CB24(arg0, &battle_loader_prefix_format);
        break;
    }
}
