typedef struct FileRequestTakeResultOwner {
    void *field_00;
    void *field_04;
} FileRequestTakeResultOwner;

extern void arena_free_list2(FileRequestTakeResultOwner *owner);

void *file_request_take_result(FileRequestTakeResultOwner *owner) {
    void *result;

    if (owner->field_00 != 0) {
        return 0;
    }

    result = owner->field_04;
    arena_free_list2(owner);
    return result;
}
