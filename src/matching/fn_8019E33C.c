typedef unsigned char u8;
typedef signed int s32;

typedef struct CardMenuDropBackdropAndCloseResource {
    u8 pad_00[0x18];
    u8 flags_18;
} CardMenuDropBackdropAndCloseResource;

typedef struct CardMenuDropBackdropAndCloseInner {
    u8 pad_00[0x208];
    CardMenuDropBackdropAndCloseResource *resource_208;
} CardMenuDropBackdropAndCloseInner;

typedef struct CardMenuDropBackdropAndCloseObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuDropBackdropAndCloseInner *inner_24;
} CardMenuDropBackdropAndCloseObject;

extern s32 screen_fading;
extern void card_menu_close_displays(CardMenuDropBackdropAndCloseObject *object);

void card_menu_drop_backdrop_and_close(CardMenuDropBackdropAndCloseObject *object) {
    if (screen_fading == 0) {
        CardMenuDropBackdropAndCloseResource *resource = object->inner_24->resource_208;

        if (resource != 0) {
            resource->flags_18 |= 0x40;
            object->inner_24->resource_208 = 0;
        }

        card_menu_close_displays(object);
        object->state_19 = 0x20;
    }
}
