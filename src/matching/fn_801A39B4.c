typedef unsigned short u16;

extern char save_file_name_base[];
__declspec(section ".sdata2") extern const char memory_card_has_skies_save_format[];

extern void fn_8025CB24(char* destination, const char* format, ...);
extern void fn_8025F120(char* destination, char* source);
extern void fn_8025F0B0(char* destination, char* source);

void save_file_name_for_index(u16 index, char* path) {
    char name[8];

    fn_8025CB24(name, memory_card_has_skies_save_format, index);
    fn_8025F120(path, save_file_name_base);
    fn_8025F0B0(path, name);
}
