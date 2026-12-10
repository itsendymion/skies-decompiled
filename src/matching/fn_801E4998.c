struct ResourceState;
extern int file_request_is_complete(struct ResourceState *state);

int archive_read_completed(struct ResourceState *state) {
    return file_request_is_complete(state);
}
