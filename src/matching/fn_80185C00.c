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
extern MuralScreenRunResource *lbl_803470D0;
extern s16 lbl_803470D4;
extern s16 lbl_803470D6;
extern u32 lbl_80347110;
extern void *lbl_80347154;
extern const char lbl_802B4494[];
__declspec(section ".sdata2") extern char lbl_8034B248[];
__declspec(section ".sdata2") extern char lbl_8034B250[];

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
    fn_8025CB24(path, lbl_802B4494, lbl_803470D6 + 1);
    if ((s8)script_byte_variables[0x64 + lbl_803470D6] < 3) {
        fn_8025F0B0(path, lbl_8034B248);
    } else {
        fn_8025F0B0(path, lbl_8034B250);
    }
    lbl_803470D0 = model_load_with_textures(path);
    texture_cache_register_list(lbl_803470D0->header_04->model_20);
}

static inline void fn_80185C00_unload(void)
{
    texture_cache_release_list(lbl_803470D0->header_04->model_20, 1);
    arena_free_list0_clone(lbl_803470D0);
    lbl_803470D0 = 0;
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
        lbl_803470D4 = 0x280;
        lbl_803470D6 = first - 1;
        fn_80185C00_load(path);
        sound_effect_play(2, 1, 4);
        break;
    case 2:
        mural_screen_draw_header(lbl_803470D4, lbl_803470D6, 0);
        lbl_803470D4 -= 0x60;
        if (lbl_803470D4 <= 0) {
            lbl_803470D4 = 0;
            *(u32 *)(menu_screen_table + 0x340) = 3;
        }
        break;
    case 3:
        mural_screen_draw_header(lbl_803470D4, lbl_803470D6, count);
        flags = pad_record_table[0]->flags_08;
        if (flags & 0x200) {
            *(u32 *)(menu_screen_table + 0x340) = 0x18;
            sound_effect_play(2, 1, 4);
        } else if ((flags & 0x40) && count > 1) {
            *(u32 *)(menu_screen_table + 0x340) = 0x14;
            lbl_803470D4 = 0;
            sound_effect_play(2, 1, 4);
        } else if ((flags & 0x20) && count > 1) {
            *(u32 *)(menu_screen_table + 0x340) = 0x15;
            lbl_803470D4 = 0;
            sound_effect_play(2, 1, 4);
        }
        break;
    case 0x18:
        mural_screen_draw_header(lbl_803470D4, lbl_803470D6, 0);
        mural_screen_place_rows();
        *(u32 *)(menu_screen_table + 0x340) = 0x12;
        break;
    case 0x12:
        mural_screen_draw_header(lbl_803470D4, lbl_803470D6, 0);
        lbl_803470D4 += 0x60;
        if (lbl_803470D4 >= 0x280) {
            lbl_803470D4 = 0;
            *(u32 *)(menu_screen_table + 0x340) = 0x13;
            fn_80185C00_unload();
            mural_screen_release_resources();
        }
        break;
    case 0x13:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x2FC) = 0;
            lbl_80347110 = 2;
            field_menu_select_screen_record(2);
        } else if (menu_input_fires(lbl_80347154, 2) != 0 ||
                   menu_input_fires(lbl_80347154, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x2FC) = 0;
            lbl_80347110 = 2;
            field_menu_select_screen_record(2);
        }
        break;
    case 0x14:
        lbl_803470D4 += 0x60;
        mural_screen_draw_header(lbl_803470D4, lbl_803470D6, 0);
        if (lbl_803470D4 >= 0x2E0) {
            lbl_803470D4 = 0x280;
            do {
                lbl_803470D6--;
                if (lbl_803470D6 < 0) {
                    lbl_803470D6 = 7;
                }
            } while (!fn_80185C00_flag_set((u32 *)event_flag_bits, lbl_803470D6 + 0xAC8));
            *(u32 *)(menu_screen_table + 0x340) = 0x16;
        }
        break;
    case 0x15:
        lbl_803470D4 += 0x60;
        mural_screen_draw_header(lbl_803470D4, lbl_803470D6, 0);
        if (lbl_803470D4 >= 0x2E0) {
            lbl_803470D4 = 0x280;
            do {
                lbl_803470D6++;
                if (lbl_803470D6 > 7) {
                    lbl_803470D6 = 0;
                }
            } while (!fn_80185C00_flag_set((u32 *)event_flag_bits, lbl_803470D6 + 0xAC8));
            *(u32 *)(menu_screen_table + 0x340) = 0x16;
        }
        break;
    case 0x16:
        fn_80185C00_unload();
        fn_80185C00_load(path);
        *(u32 *)(menu_screen_table + 0x340) = 0x17;
        sound_effect_play(2, 1, 4);
    case 0x17:
        mural_screen_draw_header(lbl_803470D4, lbl_803470D6, 0);
        lbl_803470D4 -= 0x60;
        if (lbl_803470D4 <= 0) {
            lbl_803470D4 = 0;
            *(u32 *)(menu_screen_table + 0x340) = 3;
        }
        break;
    }
    return 0;
}
