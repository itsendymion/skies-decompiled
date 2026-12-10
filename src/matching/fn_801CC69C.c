extern void *loader_open_sync(const char *path);

void *file_open_forward(const char *path) {
    return loader_open_sync(path);
}
