struct Fn801CC1B4Owner;
extern struct Fn801CC1B4Owner *file_request_queue_read(const char *path);

struct Fn801CC1B4Owner *archive_queue_read(const char *path) {
    return file_request_queue_read(path);
}
