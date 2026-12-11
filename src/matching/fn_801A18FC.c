typedef unsigned char u8;
typedef float f32;

typedef struct SaveMenuState0Child {
    u8 command;
    u8 mode;
    u8 state;
} SaveMenuState0Child;

extern f32 lbl_8034B638;

extern void fade_start_to_black(f32 value);
extern void menu_save_field_view(void);

void save_menu_state0(void* object) {
    u8* object_bytes = object;
    SaveMenuState0Child* child = *(SaveMenuState0Child**)(object_bytes + 0x24);

    if (child->mode == 1) {
        fade_start_to_black(lbl_8034B638);
    } else {
        menu_save_field_view();
        child = *(SaveMenuState0Child**)(object_bytes + 0x24);
        child->state = 0xFF;
    }

    object_bytes[0x19] = 1;
}
