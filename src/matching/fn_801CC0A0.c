typedef struct Fn801CC0A0Owner {
    void *field_00;
    void *field_04;
} Fn801CC0A0Owner;

extern void arena_free_list2(Fn801CC0A0Owner *owner);

void *file_request_take_result(Fn801CC0A0Owner *owner) {
    void *result;

    if (owner->field_00 != 0) {
        return 0;
    }

    result = owner->field_04;
    arena_free_list2(owner);
    return result;
}
