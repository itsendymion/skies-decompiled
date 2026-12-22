typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CardMenuDrawModeSpritesResourceTable {
    u8 *base;
    u32 count;
    u32 *offsets;
} CardMenuDrawModeSpritesResourceTable;

typedef struct CardMenuDrawModeSpritesInner {
    u8 pad_00[6];
    u8 mode;
    u8 pad_07[0x11];
    f32 field_18;
} CardMenuDrawModeSpritesInner;

typedef struct CardMenuDrawModeSpritesObject {
    u8 pad_00[0x24];
    CardMenuDrawModeSpritesInner *inner_24;
} CardMenuDrawModeSpritesObject;

typedef struct CardMenuDrawModeSpritesRoot {
    u8 pad_00[0x0C];
    void *field_0C;
    u8 pad_10[4];
    CardMenuDrawModeSpritesResourceTable *resources_14;
    u8 pad_18[8];
} CardMenuDrawModeSpritesRoot;

typedef struct CardMenuDrawModeSpritesEvent {
    void *resource;
    void *owner;
    void *extra;
    f32 field_0C;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    u16 field_28;
    u16 field_2A;
} CardMenuDrawModeSpritesEvent;

extern CardMenuDrawModeSpritesRoot menu_resource_root;
extern const f32 lbl_8034B640;
extern const f32 lbl_8034B658;
extern const f32 lbl_8034B67C;
extern const f32 lbl_8034B680;
extern const f32 lbl_8034B684;
extern const f32 lbl_8034B688;

extern void *sprite_file_find_group(CardMenuDrawModeSpritesResourceTable *table, u32 index);
extern void menu_sprites_draw_list_scaled_rotated(CardMenuDrawModeSpritesEvent *event);

void card_menu_draw_mode_sprites(CardMenuDrawModeSpritesObject *object) {
    CardMenuDrawModeSpritesEvent event;
    f32 zero;

    zero = lbl_8034B658;
    event.owner = menu_resource_root.field_0C;
    event.field_18 = zero;
    event.field_1C = object->inner_24->field_18;
    event.field_20 = zero;
    event.field_24 = zero;
    event.field_28 = 1;

    if (object->inner_24->mode != 0) {
        event.resource = sprite_file_find_group(menu_resource_root.resources_14, 0x0F);
        event.field_0C = lbl_8034B640;
        event.field_10 = lbl_8034B67C;
        event.field_14 = lbl_8034B680;
        event.field_2A = 1;
        menu_sprites_draw_list_scaled_rotated(&event);
    }

    if (object->inner_24->mode != 4) {
        event.resource = sprite_file_find_group(menu_resource_root.resources_14, 0x10);
        event.field_0C = lbl_8034B640;
        event.field_10 = lbl_8034B684;
        event.field_14 = lbl_8034B688;
        event.field_2A = 1;
        menu_sprites_draw_list_scaled_rotated(&event);
    }
}
