typedef unsigned int u32;

extern u32 fwrite(const void *buffer, u32 element_size, u32 element_count,
                  void *file);

void *__FileWrite(void *file, const void *buffer, u32 length) {
    if (fwrite(buffer, 1, length, file) == length) {
        return file;
    }

    return 0;
}
