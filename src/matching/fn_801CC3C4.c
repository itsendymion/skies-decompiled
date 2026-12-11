typedef struct FileLoadWholeOwner {
    char pad_00[0x48];
    void *field_48;
    char pad_4C[0x8];
    int field_54;
} FileLoadWholeOwner;

extern FileLoadWholeOwner *loader_open_sync(const char *path);
extern void loader_release(FileLoadWholeOwner *arg0);
extern void loader_load_sync(FileLoadWholeOwner *arg0);
extern void *arena_allocate_tracked(int size);

void *file_load_whole(const char *path) {
    FileLoadWholeOwner *owner;
    void *buffer;

    owner = loader_open_sync(path);
    if (owner == 0) {
        return 0;
    }

    buffer = arena_allocate_tracked(owner->field_54);
    if (buffer == 0) {
        return 0;
    }

    owner->field_48 = buffer;
    loader_load_sync(owner);
    loader_release(owner);

    return buffer;
}
