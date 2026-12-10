typedef struct Fn801CC608Owner {
    char pad_00[0x48];
    void *field_48;
} Fn801CC608Owner;

extern int loader_load_sync(Fn801CC608Owner *owner);

int file_load_into_buffer_waiting(Fn801CC608Owner *owner, void *buffer, int size) {
    owner->field_48 = buffer;
    return loader_load_sync(owner);
}
