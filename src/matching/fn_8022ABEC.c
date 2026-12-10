typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

extern char *aram_cache_file_paths[16];
extern char *fn_8025ED74(char *str, const char *substr);

s32 aram_cache_find_path(const char *path) {
    char lower[0x40];
    char *dst;
    u32 index;
    s32 ch;

    if ((dst = lower) != 0 && path != 0) {
        for (;;) {
            ch = *path;
            if ((s8)ch == 0) {
                break;
            }
            if ((s8)ch >= 'A' && (s8)ch <= 'Z') {
                *dst = ch + ('a' - 'A');
            } else {
                *dst = ch;
            }
            path++;
            dst++;
        }
        *dst = 0;
    }

    index = 0;
    while (index < 16) {
        if (fn_8025ED74(aram_cache_file_paths[index], lower) != 0) {
            return index;
        }
        index++;
    }

    return -1;
}
