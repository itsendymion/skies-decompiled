typedef unsigned char u8;
typedef signed char s8;

extern const u8 upper_case_table[0x100];
extern int fn_8025EF88(const u8 *left, const u8 *right);
extern char *fn_8025F120(void *dst, const char *src);
extern char *fn_8025F0B0(char *dst, const char *src);
extern unsigned long strlen(const char *string);

char *render_texture_file_name(char *dst, const char *resource, const char *suffix)
{
    s8 *cursor;
    s8 value;
    s8 extension[5];
    int length;
    int upper;

    length = strlen(resource);
    if (length > 4) {
        unsigned long address = (unsigned long)length;

        address += (unsigned long)resource;
        fn_8025F120(extension, (const char *)(address - 4));
        cursor = (s8 *)extension;
        while ((value = *cursor) != '\0') {
            upper = value;
            *cursor = (upper == -1) ? -1 : upper_case_table[(u8)upper];
            cursor++;
        }
    } else {
        extension[0] = '\0';
    }

    if (extension[0] == '.') {
        if (fn_8025EF88((const u8 *)extension, (const u8 *)suffix) != 0) {
            fn_8025F120(dst, resource);
            return fn_8025F0B0(dst, suffix);
        }

        return fn_8025F120(dst, resource);
    }

    fn_8025F120(dst, resource);
    return fn_8025F0B0(dst, suffix);
}
