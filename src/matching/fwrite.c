typedef unsigned int size_t;

typedef struct _FILE FILE;

extern size_t __fwrite(const void *buffer, size_t size, size_t count, FILE *stream);

size_t fwrite(const void *buffer, size_t size, size_t count, FILE *stream) {
    return __fwrite(buffer, size, count, stream);
}
