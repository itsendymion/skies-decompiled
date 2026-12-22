typedef unsigned short u16;

extern char save_file_name_base[];
__declspec(section ".sdata2") extern const char memory_card_has_skies_save_format[];

extern void fn_8025CB24(char *dst, const char *format, ...);
extern void fn_8025F120(char *dst, char *src);
extern void fn_8025F0B0(char *dst, char *src);
extern int memory_card_find_skies_save(void *arg0, char *arg1, void *arg2);

/* Returns 1 when the card in arg0's channel holds any of the save files
 * SA_LEGENDS.000 .. SA_LEGENDS.006; stops early on errors other than
 * "no such file".
 */
int memory_card_has_skies_save(void *arg0) {
    char path[0x28];
    char name[8];
    int i;
    int found;
    int stop;

    i = 0;
    found = 0;
    stop = 0;
    while (i < 7 && stop == 0) {
        int result;

        /* ".%03d" appended to "SA_LEGENDS" */
        fn_8025CB24(name, memory_card_has_skies_save_format, (u16)i);
        fn_8025F120(path, save_file_name_base);
        fn_8025F0B0(path, name);
        result = memory_card_find_skies_save(arg0, path, 0);
        if (result == 0) {
            stop = 1;
            found = 1;
        /* -4: file not found, try the next number */
        } else if (result != -4) {
            stop = 1;
        }
        i++;
    }
    return found;
}
