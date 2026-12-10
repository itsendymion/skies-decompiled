typedef unsigned short u16;

extern char lbl_802B4978[];
__declspec(section ".sdata2") extern const char lbl_8034B6A0[];

extern void fn_8025CB24(char* destination, const char* format, ...);
extern void fn_8025F120(char* destination, char* source);
extern void fn_8025F0B0(char* destination, char* source);

void save_file_name_for_index(u16 index, char* path) {
    char name[8];

    fn_8025CB24(name, lbl_8034B6A0, index);
    fn_8025F120(path, lbl_802B4978);
    fn_8025F0B0(path, name);
}
