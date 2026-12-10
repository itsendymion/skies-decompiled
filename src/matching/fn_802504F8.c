typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXTlutFmt {
    GX_TL_IA8,
    GX_TL_RGB565,
    GX_TL_RGB5A3
} GXTlutFmt;

typedef struct GXTlutObject {
    u32 texture_lookup;
    u32 load_command;
    u16 entry_count;
} GXTlutObject;

void fn_802504F8(
    void *object,
    void *lookup_table,
    GXTlutFmt format,
    u16 entry_count
) {
    GXTlutObject *texture_lookup = (GXTlutObject *)object;

    texture_lookup->texture_lookup = 0;
    texture_lookup->texture_lookup =
        (texture_lookup->texture_lookup & ~(3U << 10)) |
        (format << 10);
    texture_lookup->load_command =
        (texture_lookup->load_command & ~0x001FFFFFU) |
        (((u32)lookup_table & 0x3FFFFFFFU) >> 5);
    texture_lookup->load_command =
        (texture_lookup->load_command & 0x00FFFFFFU) |
        0x64000000U;
    texture_lookup->entry_count = entry_count;
}
