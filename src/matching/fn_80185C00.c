typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MuralScreenRunHeader {
    u8 pad_00[0x20];
    void *model_20;
} MuralScreenRunHeader;

typedef struct MuralScreenRunResource {
    u8 pad_00[4];
    MuralScreenRunHeader *header_04;
} MuralScreenRunResource;

typedef struct MuralScreenRunController {
    u8 pad_00[8];
    u32 flags_08;
} MuralScreenRunController;

extern u8 event_flag_bits[];
extern u8 menu_screen_table[];
extern u8 script_byte_variables[];
extern MuralScreenRunController *pad_record_table[];
extern MuralScreenRunResource *mural_picture;
extern s16 mural_picture_x;
extern s16 mural_index;
extern u32 field_menu_screen;
extern void *menu_pad_index;
extern const char mural_picture_path_format[];
__declspec(section ".sdata2") extern char mural_picture_early_suffix[];
__declspec(section ".sdata2") extern char mural_picture_full_suffix[];

extern void mural_screen_load_archive(void);
extern s32 fn_8025CB24(char *destination, const char *format, ...);
extern char *fn_8025F0B0(char *destination, const char *source);
extern MuralScreenRunResource *model_load_with_textures(char *path);
extern void texture_cache_register_list(void *model);
extern void sound_effect_play(s32 first, s32 second, s32 third);
extern void mural_screen_draw_header(s32 x, s32 index, s32 count);
extern void mural_screen_place_rows(void);
extern void texture_cache_release_list(void *model, s32 mode);
extern void arena_free_list0_clone(void *resource);
extern void mural_screen_release_resources(void);
extern s32 field_menu_any_node_box_busy(void);
extern s32 menu_input_fires(void *table, s32 value);
extern void field_menu_release_node_boxes(void);
extern void field_menu_select_screen_record(s32 value);

static inline u8 fn_80185C00_flag(u32 *table, u32 bit)
{
    return (table[bit >> 5] & (1U << (bit & 0x1F))) != 0;
}

/* Retail materialises the bit test (neg/or/srwi.) before the loop test with the
 * and result in a scratch temp (r3): a boolean expression normalised again
 * through a variable, as the head loop's unrolled `set = flag; if (set)`. */
static inline s32 fn_80185C00_flag_set(u32 *table, u32 bit)
{
    s32 set;

    set = (table[bit >> 5] & (1U << (bit & 0x1F))) != 0;
    set = set != 0;
    return set;
}

static inline void fn_80185C00_load(char *path)
{
    fn_8025CB24(path, mural_picture_path_format, mural_index + 1);
    if ((s8)script_byte_variables[0x64 + mural_index] < 3) {
        fn_8025F0B0(path, mural_picture_early_suffix);
    } else {
        fn_8025F0B0(path, mural_picture_full_suffix);
    }
    mural_picture = model_load_with_textures(path);
    texture_cache_register_list(mural_picture->header_04->model_20);
}

static inline void fn_80185C00_unload(void)
{
    texture_cache_release_list(mural_picture->header_04->model_20, 1);
    arena_free_list0_clone(mural_picture);
    mural_picture = 0;
}

s32 mural_screen_run(void)
{
    char path[0x28];
    s32 i;
    s32 count;
    s32 first;
    u32 flags;
    u8 set;

    first = 0;
    count = 0;
    for (i = 0; i < 8; i++) {
        set = fn_80185C00_flag((u32 *)event_flag_bits, i + 0xAC8);
        if (set) {
            if (first == 0) {
                first = i + 1;
            }
            count++;
        }
    }

    switch (*(u32 *)(menu_screen_table + 0x340)) {
    case 0:
        *(u32 *)(menu_screen_table + 0x340) = 2;
        mural_screen_load_archive();
        mural_picture_x = 0x280;
        mural_index = first - 1;
        fn_80185C00_load(path);
        sound_effect_play(2, 1, 4);
        break;
    case 2:
        mural_screen_draw_header(mural_picture_x, mural_index, 0);
        mural_picture_x -= 0x60;
        if (mural_picture_x <= 0) {
            mural_picture_x = 0;
            *(u32 *)(menu_screen_table + 0x340) = 3;
        }
        break;
    case 3:
        mural_screen_draw_header(mural_picture_x, mural_index, count);
        flags = pad_record_table[0]->flags_08;
        if (flags & 0x200) {
            *(u32 *)(menu_screen_table + 0x340) = 0x18;
            sound_effect_play(2, 1, 4);
        } else if ((flags & 0x40) && count > 1) {
            *(u32 *)(menu_screen_table + 0x340) = 0x14;
            mural_picture_x = 0;
            sound_effect_play(2, 1, 4);
        } else if ((flags & 0x20) && count > 1) {
            *(u32 *)(menu_screen_table + 0x340) = 0x15;
            mural_picture_x = 0;
            sound_effect_play(2, 1, 4);
        }
        break;
    case 0x18:
        mural_screen_draw_header(mural_picture_x, mural_index, 0);
        mural_screen_place_rows();
        *(u32 *)(menu_screen_table + 0x340) = 0x12;
        break;
    case 0x12:
        mural_screen_draw_header(mural_picture_x, mural_index, 0);
        mural_picture_x += 0x60;
        if (mural_picture_x >= 0x280) {
            mural_picture_x = 0;
            *(u32 *)(menu_screen_table + 0x340) = 0x13;
            fn_80185C00_unload();
            mural_screen_release_resources();
        }
        break;
    case 0x13:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x2FC) = 0;
            field_menu_screen = 2;
            field_menu_select_screen_record(2);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x2FC) = 0;
            field_menu_screen = 2;
            field_menu_select_screen_record(2);
        }
        break;
    case 0x14:
        mural_picture_x += 0x60;
        mural_screen_draw_header(mural_picture_x, mural_index, 0);
        if (mural_picture_x >= 0x2E0) {
            mural_picture_x = 0x280;
            do {
                mural_index--;
                if (mural_index < 0) {
                    mural_index = 7;
                }
            } while (!fn_80185C00_flag_set((u32 *)event_flag_bits, mural_index + 0xAC8));
            *(u32 *)(menu_screen_table + 0x340) = 0x16;
        }
        break;
    case 0x15:
        mural_picture_x += 0x60;
        mural_screen_draw_header(mural_picture_x, mural_index, 0);
        if (mural_picture_x >= 0x2E0) {
            mural_picture_x = 0x280;
            do {
                mural_index++;
                if (mural_index > 7) {
                    mural_index = 0;
                }
            } while (!fn_80185C00_flag_set((u32 *)event_flag_bits, mural_index + 0xAC8));
            *(u32 *)(menu_screen_table + 0x340) = 0x16;
        }
        break;
    case 0x16:
        fn_80185C00_unload();
        fn_80185C00_load(path);
        *(u32 *)(menu_screen_table + 0x340) = 0x17;
        sound_effect_play(2, 1, 4);
    case 0x17:
        mural_screen_draw_header(mural_picture_x, mural_index, 0);
        mural_picture_x -= 0x60;
        if (mural_picture_x <= 0) {
            mural_picture_x = 0;
            *(u32 *)(menu_screen_table + 0x340) = 3;
        }
        break;
    }
    return 0;
}
