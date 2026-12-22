typedef int s32;
typedef unsigned char u8;

typedef struct LoaderOpenSteppedOwner {
    s32 state;
    char subobject_04[0x34];
    s32 field_38;
    char pad_3C[0x8];
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    char pad_58[0x4];
    u8 field_5C;
    char pad_5D[0x3];
    s32 field_60;
    char pad_64[0xC];
    void *field_70;
    char pad_74[0x4];
    void *field_78;
    char pad_7C[0x8];
    s32 field_84;
} LoaderOpenSteppedOwner;

__declspec(section ".sdata2") extern const char loader_source_name[];

extern void *arena_allocate_tracked(s32 size);
extern void boot_report_fatal_error(const char *file, s32 line, const char *message, ...);
extern s32 fn_8023A4B0(const char *path);
extern s32 fn_8023A7A4(s32 handle, void *out);

#pragma optimize_for_size on
/*
 * Opens `path` into a new 0xA0-byte file loader in state 2 / step 1, with a
 * 0x1000-byte header/window buffer; returns null if the path or open fails.
 * loader_step_aklz then steps the load.
 */
LoaderOpenSteppedOwner *loader_open_stepped(const char *path) {
    LoaderOpenSteppedOwner *owner;
    s32 handle;

    owner = arena_allocate_tracked(0xA0);
    if (owner == 0) {
        boot_report_fatal_error(loader_source_name, 0x425, 0);
    }

    handle = fn_8023A4B0(path);
    if (handle == -1) {
        return 0;
    }

    if (fn_8023A7A4(handle, owner->subobject_04) != 1) {
        return 0;
    }

    /* Total size = file length from the DVD file info. */
    owner->field_60 = owner->field_38;
    owner->field_70 = 0;
    owner->field_78 = arena_allocate_tracked(0x1000);
    if (owner->field_78 == 0) {
        boot_report_fatal_error(loader_source_name, 0x447, 0);
    }

    owner->field_54 = 0;
    owner->field_5C = 1;
    owner->field_44 = 0;
    owner->field_84 = 0;
    owner->state = 2;
    owner->field_48 = 0;
    owner->field_4C = 0;
    owner->field_50 = 0;

    return owner;
}
#pragma optimize_for_size reset
