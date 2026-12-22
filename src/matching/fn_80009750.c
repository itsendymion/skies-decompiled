__declspec(section ".sdata2") extern const char battle_std_path_start[];
__declspec(section ".sdata2") extern const char battle_std_path_suffix[];
extern const char battle_std_path_format[];

typedef signed char s8;

extern void fn_8025F120(char *dst, const char *src);
extern void fn_8025F0B0(char *dst, const char *src);
extern void fn_8025CB24(char *dst, const char *fmt, ...);
extern void battle_string_strip_extension(char *str);
extern void battle_resource_load_table_file(char *path, void *arg1, int arg2);

/* Builds "/<path><suffix>.STD" (or "<path><suffix>.STD" for an absolute
   path), with the suffix cut at its first '.', and loads that table
   through battle_resource_load_table_file in merge mode. */
void battle_std_table_load(s8 *path_part, const char *suffix_src, void *arg2) {
    char suffix[0x40];
    char path[0x80];

    fn_8025F120(suffix, suffix_src);
    battle_string_strip_extension(suffix);

    if (path_part[0] != '/') {
        /* battle_std_path_start = "/", battle_std_path_suffix = ".STD". */
        fn_8025F120(path, battle_std_path_start);
        fn_8025F0B0(path, (const char *)path_part);
        fn_8025F0B0(path, suffix);
        fn_8025F0B0(path, battle_std_path_suffix);
    } else {
        /* "%s%s.STD" */
        fn_8025CB24(path, battle_std_path_format, path_part, suffix);
    }

    battle_resource_load_table_file(path, arg2, 1);
}
