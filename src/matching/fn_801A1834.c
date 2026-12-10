typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct Fn801A1834Inner {
    u8 command;
    u8 mode;
    u8 pad_02[0x0E];
    u16 value_10;
    u8 pad_12[0x1F6];
    void *resource_208;
} Fn801A1834Inner;

typedef struct Fn801A1834Object {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn801A1834Inner *inner_24;
    void *resource_28;
} Fn801A1834Object;

extern s32 screen_fading;
extern f32 lbl_8034B638;

extern void save_menu_load_resident_files(Fn801A1834Inner *inner);
extern void capture_find_or_setup_texture(s32 value);
extern void save_menu_load_shared_resources(void);
extern void card_menu_load_location_file(Fn801A1834Object *object);
extern void card_menu_build_save_image(Fn801A1834Object *object);
extern void *save_display_backdrop_create(Fn801A1834Object *object);
extern void menu_input_repeat_reset(void);
extern void fade_restart_with_idle_dimmer(void);
extern void fade_set_black_now(void);
extern void fade_start_from_black(f32 value);

void card_menu_state_load_resources(Fn801A1834Object *object) {
    Fn801A1834Inner *inner = object->inner_24;

    if (inner->mode == 1 && screen_fading != 0) {
        return;
    }

    save_menu_load_resident_files(inner);

    inner = object->inner_24;
    if (inner->mode == 1 && inner->command == 0) {
        capture_find_or_setup_texture(0);
    }

    save_menu_load_shared_resources();

    inner = object->inner_24;
    if (inner->mode == 0) {
        if (inner->value_10 >= 60) {
            card_menu_load_location_file(object);
        }
        card_menu_build_save_image(object);
    }

    object->inner_24->resource_208 = save_display_backdrop_create(object);
    menu_input_repeat_reset();
    fade_restart_with_idle_dimmer();
    fade_set_black_now();
    fade_start_from_black(lbl_8034B638);
    object->state_19 = 2;
}
