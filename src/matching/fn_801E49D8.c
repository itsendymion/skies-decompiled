extern void *file_load_whole(const char *path);

void *archive_load_whole(const char *path) {
    return file_load_whole(path);
}
