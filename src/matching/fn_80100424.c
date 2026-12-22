typedef unsigned short u16;

extern char named_file_none_name[];
extern u16 field_file_request_id;
extern char* field_directory;

extern void file_path_join_or_split(char* path, char* parent, char* basename);
extern void fn_80250850(void);
extern int fn_8025EF88(char* lhs, char* rhs);
extern void fn_8025F0B0(char* dst, char* src);
extern void fn_8025F120(char* dst, char* src);
extern void* field_data_find_node(char* basename);
extern void* field_data_request(char* path, int value);

void* named_file_request(char* route) {
    char basename[0x20];
    char path[0x40];

    fn_80250850();
    fn_8025F120(path, field_directory);
    file_path_join_or_split(route, 0, basename);
    fn_8025F0B0(path, basename);

    if (fn_8025EF88(basename, named_file_none_name) == 0) {
        return 0;
    }

    if (field_data_find_node(basename) != 0) {
        return 0;
    }

    return field_data_request(path, field_file_request_id++);
}
