typedef unsigned int u32;

__declspec(section ".init") void *memcpy(
    void *destination,
    const void *source,
    u32 length
) {
    const char *source_byte;
    char *destination_byte;
    int reverse = (u32)source < (u32)destination;

    if (!reverse) {
        for (source_byte = (const char *)source - 1,
             destination_byte = (char *)destination - 1,
             length++;
             --length;) {
            *++destination_byte = *++source_byte;
        }
    } else {
        for (source_byte = (const char *)source + length,
             destination_byte = (char *)destination + length,
             length++;
             --length;) {
            *--destination_byte = *--source_byte;
        }
    }

    return destination;
}
