typedef unsigned int u32;

typedef struct StringControl {
    char *buffer;
    u32 capacity;
    u32 written;
} StringControl;

extern void *memcpy(void *destination, const void *source, u32 length);

void *fn_8025CDC4(void *context, const void *buffer, u32 length) {
    u32 copied;
    StringControl *control = (StringControl *)context;

    copied = ((control->written + length) <= control->capacity)
                 ? length
                 : control->capacity - control->written;
    memcpy(control->buffer + control->written, buffer, copied);
    control->written += copied;
    return (void *)1;
}
