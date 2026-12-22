typedef unsigned int u32;

typedef struct ResourceSlots {
    void *slot0;
    void *slot1;
} ResourceSlots;

typedef struct Loader {
    unsigned char pad_00[0x54];
    u32 size_54;
} Loader;

typedef struct { int slot0; int slot1; } ChannelFlags;
extern ChannelFlags card_mounted;
extern ResourceSlots card_work_areas;
extern void *memory_card_banner_tpl;
extern void *memory_card_icon_tpl;
extern unsigned char display_cache_initialized;
extern int heap_current_index;
extern unsigned char tpl_file_cache[];
extern const char memory_card_banner_path[];
extern const char memory_card_icon_path[];

extern void disc_change_to_saved_directory(void);
extern Loader *file_open_forward(const char *path);
extern int file_load_into_buffer_waiting(Loader *loader, void *buffer, int size);
extern void stepped_loader_release_forward(Loader *loader);
extern void *heap_allocate_zeroed(int heap_index, u32 size);
extern void *fn_80252FF0(void *owner, const char *path);
extern void *fn_80252EB8(void *owner, const char *path, void *resource,
                         void (*callback)(int));
extern void save_menu_relocate_tpl(void *texture_palette);
extern void save_menu_release_resident_callback(int value);

static inline void load_resident(void **slot, const char *name)
{
    void (*callback)(int) = save_menu_release_resident_callback;
    Loader *loader;
    u32 size;
    int status;

    if (display_cache_initialized != 0) {
        *slot = fn_80252FF0(tpl_file_cache, name);
    }
    if (*slot == 0) {
        disc_change_to_saved_directory();
        loader = file_open_forward(name);
        size = loader->size_54;
        *slot = heap_allocate_zeroed(heap_current_index, (size + 0x1F) & ~0x1F);
        do {
            status = file_load_into_buffer_waiting(loader, *slot, size);
        } while (status <= 0);
        stepped_loader_release_forward(loader);
        save_menu_relocate_tpl(*slot);
        if (display_cache_initialized != 0) {
            fn_80252EB8(tpl_file_cache, name, *slot, callback);
            fn_80252FF0(tpl_file_cache, name);
        }
    }
}

void save_menu_load_resident_files(void *menu)
{
    card_work_areas.slot0 = 0;
    card_mounted.slot0 = 0;
    card_work_areas.slot1 = 0;
    card_mounted.slot1 = 0;

    load_resident(&memory_card_banner_tpl, memory_card_banner_path);
    load_resident(&memory_card_icon_tpl, memory_card_icon_path);
}
