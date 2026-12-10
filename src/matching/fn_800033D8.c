typedef unsigned char u8;
typedef unsigned int u32;

__declspec(section ".init") void *fn_800033D8(
    void *destination,
    const void *source,
    u32 length
)
{
    const u8 *source_byte = (const u8 *)source - 1;
    u8 *destination_byte = (u8 *)destination - 1;

    length++;
    while (--length != 0) {
        *++destination_byte = *++source_byte;
    }

    return destination;
}
