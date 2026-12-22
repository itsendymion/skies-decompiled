typedef unsigned long size_t;

__declspec(section ".sdata2") extern char file_path_separator[];

extern size_t strlen(const char *str);
extern char *fn_8025ED74(char *str, const char *substr);
extern char *fn_8025F0DC(char *dst, const char *src, unsigned int n);
extern char *fn_8025F120(char *dst, const char *src);
extern void string_to_lower(char *str);

void file_path_join_or_split(char *path, char *parent, char *basename) {
    int slash_index;
    int replacing = 1;
    int parent_length;
    char *slash;

    if (path == 0 || (signed char)*path == '\0') {
        return;
    }

    do {
        slash = fn_8025ED74(path, file_path_separator);
        if (slash == 0) {
            replacing = 0;
        } else {
            *slash = '/';
        }
    } while (replacing != 0);

    if (basename != 0) {
        char *scan;

        slash_index = strlen(path) - 1;
        scan = path + slash_index;
        for (; slash_index >= 0; slash_index--, scan--) {
            if (*scan == '/') {
                break;
            }
        }

        if (slash_index < 0) {
            fn_8025F120(basename, path);
        } else {
            fn_8025F120(basename, &path[slash_index + 1]);
            string_to_lower(basename);
        }
    }

    if (parent != 0) {
        *parent = '\0';
        if (slash_index >= 0) {
            fn_8025F0DC(parent, path, slash_index + 1);
            parent[slash_index + 1] = '\0';
        }

        string_to_lower(parent);
        parent_length = strlen(parent);
        if (parent_length > 1) {
            char *last = &parent[parent_length - 1];
            if (*last == '/') {
                *last = '\0';
            }
        }
    }
}

