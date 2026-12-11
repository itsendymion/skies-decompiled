typedef struct FileLoadIntoBufferWaitingOwner {
    char pad_00[0x48];
    void *field_48;
} FileLoadIntoBufferWaitingOwner;

extern int loader_load_sync(FileLoadIntoBufferWaitingOwner *owner);

int file_load_into_buffer_waiting(FileLoadIntoBufferWaitingOwner *owner, void *buffer, int size) {
    owner->field_48 = buffer;
    return loader_load_sync(owner);
}
