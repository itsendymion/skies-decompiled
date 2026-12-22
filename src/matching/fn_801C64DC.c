typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct LoaderOpenSyncLoader {
    s32 state_00;
    u8 file_04[0x34];
    s32 length_38;
    u8 pad_3C[4];
    s32 compressed_40;
    s32 field_44;
    u8 pad_48[8];
    s32 field_50;
    s32 aligned_54;
    s32 window_58;
    u8 mode_5C;
    u8 pad_5D[3];
    s32 size_60;
    u8 pad_64[0xC];
    void *address_70;
    u8 pad_74[4];
    void *buffer_78;
    u8 pad_7C[8];
    s32 field_84;
} LoaderOpenSyncLoader;

typedef struct LoaderOpenSyncHeader {
    u8 tag[4];
    u32 magic;
    f32 version;
    s32 size;
} LoaderOpenSyncHeader;

__declspec(section ".sdata2") extern const char loader_source_name[];
extern const f32 lbl_8034BC1C;

extern void *arena_allocate_tracked(u32 size);
extern void boot_report_fatal_error(const char *file, s32 line, const char *format, ...);
extern s32 fn_8023A4B0(char *path);
extern s32 fn_8023A7A4(s32 entry, void *file);
extern void fn_8023AB88(void *file, void *address, u32 length, u32 offset, void (*callback)(void), s32 priority);
extern s32 fn_8023CD10(void *file);
extern s32 disc_error_message_for_status(void);
extern s32 disc_error_show_until_recovered(void);
extern void system_poll_reset_and_disc(s32 arg0);

LoaderOpenSyncLoader *loader_open_sync(char *path) {
    LoaderOpenSyncLoader *loader;
    LoaderOpenSyncHeader header __attribute__((aligned(32)));
    s32 entry;
    s32 compressed;

    loader = arena_allocate_tracked(0xA0);
    if (loader == 0) {
        boot_report_fatal_error(loader_source_name, 0x399, 0);
    }
    entry = fn_8023A4B0(path);
    if (entry == -1) {
        return 0;
    }
    if (fn_8023A7A4(entry, loader->file_04) != 1) {
        return 0;
    }
    loader->size_60 = loader->length_38;
    fn_8023AB88(loader->file_04, &header, 0x20, 0, 0, 2);
    while (fn_8023CD10(loader->file_04) != 0) {
        if (disc_error_message_for_status() != -1) {
            disc_error_show_until_recovered();
        }
        system_poll_reset_and_disc(0);
    }
    if (header.magic != 0x7E3F5164) {
        compressed = 0;
    } else if (header.tag[0] != 'A' || header.tag[1] != 'K' || header.tag[2] != 'L' || header.tag[3] != 'Z') {
        compressed = 0;
    } else if (lbl_8034BC1C != header.version) {
        compressed = 0;
    } else {
        compressed = 1;
    }
    loader->compressed_40 = compressed;
    if (compressed == 0) {
        loader->aligned_54 = (loader->length_38 + 0x1F) & ~0x1F;
        loader->mode_5C = 3;
        loader->window_58 = 0;
        loader->address_70 = 0;
        loader->buffer_78 = 0;
    } else {
        loader->aligned_54 = (header.size + 0x1F) & ~0x1F;
        loader->window_58 = 0x10;
        loader->mode_5C = 5;
        if (loader->size_60 < 0x20000) {
            loader->address_70 = arena_allocate_tracked(loader->size_60);
        } else {
            loader->address_70 = arena_allocate_tracked(0x20000);
        }
        if (loader->address_70 == 0) {
            boot_report_fatal_error(loader_source_name, 0x3EE, 0);
        }
        loader->buffer_78 = arena_allocate_tracked(0x1000);
        if (loader->buffer_78 == 0) {
            boot_report_fatal_error(loader_source_name, 0x3F9, 0);
        }
    }
    loader->field_44 = 0;
    loader->field_84 = 0;
    loader->state_00 = 1;
    loader->field_50 = 0;
    return loader;
}
