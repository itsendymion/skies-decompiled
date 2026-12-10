typedef unsigned char u8;
typedef signed int s32;

typedef struct Fn8019E33CResource {
    u8 pad_00[0x18];
    u8 flags_18;
} Fn8019E33CResource;

typedef struct Fn8019E33CInner {
    u8 pad_00[0x208];
    Fn8019E33CResource *resource_208;
} Fn8019E33CInner;

typedef struct Fn8019E33CObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8019E33CInner *inner_24;
} Fn8019E33CObject;

extern s32 screen_fading;
extern void card_menu_close_displays(Fn8019E33CObject *object);

void card_menu_drop_backdrop_and_close(Fn8019E33CObject *object) {
    if (screen_fading == 0) {
        Fn8019E33CResource *resource = object->inner_24->resource_208;

        if (resource != 0) {
            resource->flags_18 |= 0x40;
            object->inner_24->resource_208 = 0;
        }

        card_menu_close_displays(object);
        object->state_19 = 0x20;
    }
}
