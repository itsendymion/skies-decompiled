typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

/* "E99%02d%02d%d" and "E99%02d00%d" */
extern const char battle_e99_level_name_format[];
extern const char battle_e99_name_format[];

/* Defined as int (returns -1 or 0..5); callers declare the byte-sized
 * result, and retail sign-extends the returned register (extsb.) itself. */
extern s8 battle_name_classify_six_pairs(const char *value);
extern s8 battle_active_byte_value_normalised(s8 index);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern u8 battle_parse_save_command_name(s8 *name, s32 *output);
extern int battle_resource_register_id(void *entries, int key, void *payload);

/* Registers the numeric E99 commands for a classified resource name and
 * returns the number of registrations attempted (0 when unclassified). */
s8 battle_e99_resources_register(void *entries, const char *name, s16 unused, s16 kind, s32 payload)
{
    s32 handle;
    u8 counts[6] = {2, 2, 0, 1, 1, 1};
    char text[0x24];
    s8 count;
    s8 result;
    s32 level;
    s32 group;
    s8 i;
    s32 index;

    result = battle_name_classify_six_pairs(name);
    if (result < 0) {
        goto fail;
    }
    group = result;
    if (group == 2) {
        goto fail;
    }
    level = battle_active_byte_value_normalised(kind);
    count = counts[result];
    for (i = 0; i < count; i++) {
        index = i;
        switch (index) {
        case 0:
            fn_8025CB24(text, battle_e99_level_name_format, group, level, index);
            break;
        default:
            switch (level) {
            case 0x10:
            case 0x11:
                fn_8025CB24(text, battle_e99_level_name_format, group, level, index);
                break;
            default:
                fn_8025CB24(text, battle_e99_name_format, group, index);
                break;
            }
            break;
        }
        battle_parse_save_command_name((s8 *)text, &handle);
        battle_resource_register_id(entries, handle, (void *)payload);
    }
    return i;
fail:
    return 0;
}
