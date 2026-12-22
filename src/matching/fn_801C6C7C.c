typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct LoaderLoadSyncLoader {
    s32 state_00;
    u8 file_04[0x3C];
    s32 loaded_40;
    u8 pad_44[4];
    void *address_48;
    u8 pad_4C[8];
    s32 length_54;
    u8 pad_58[4];
    u8 mode_5C;
    u8 flag_5D;
    u8 pad_5E[6];
    s32 window_64;
    s32 cursor_68;
    s32 pending_6C;
    u8 pad_70[4];
    s32 fill_74;
    u8 *buffer_78;
    u8 pad_7C[4];
    s32 count_80;
} LoaderLoadSyncLoader;

__declspec(section ".sdata2") extern const char loader_source_name[];
extern char loader_load_message[];

extern void boot_report_fatal_error(const char *file, s32 line, const char *format, ...);
extern void fn_8023AB88(void *file, void *address, u32 length, u32 offset, void (*callback)(void), s32 priority);
extern void system_poll_reset_and_disc(s32 arg0);
extern s32 disc_error_message_for_status(void);
extern s32 disc_error_show_until_recovered(void);
extern s32 fn_8023CD10(void *file);
extern void aklz_decode_file_sync(LoaderLoadSyncLoader *loader);

s32 loader_load_sync(LoaderLoadSyncLoader *loader)
{
    s32 i;

    if (loader->state_00 == 2) {
        loader->state_00 = 0;
        boot_report_fatal_error(loader_source_name, 0x1DB, loader_load_message);
        return loader->state_00;
    }
    if (loader->loaded_40 == 0) {
        fn_8023AB88(loader->file_04, loader->address_48, loader->length_54, 0, 0, 2);
        while (fn_8023CD10(loader->file_04) != 0) {
            system_poll_reset_and_disc(0);
            if (disc_error_message_for_status() != -1) {
                disc_error_show_until_recovered();
            }
        }
        loader->state_00 = 4;
        return loader->length_54;
    }
    loader->window_64 = 0x10;
    loader->pending_6C = loader->cursor_68 = i = 0;
    loader->fill_74 = 0xFEE;
    for (; i < 0xFEE; i++) {
        loader->buffer_78[i] = 0;
    }
    loader->count_80 = 0;
    loader->mode_5C = 6;
    loader->flag_5D = 1;
    aklz_decode_file_sync(loader);
    loader->state_00 = 4;
    return loader->length_54;
}
