typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CardMenuWaitAOrBChild {
    u8 pad_000[0x20C];
    void *resource;
} CardMenuWaitAOrBChild;

typedef struct CardMenuWaitAOrBObject {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1A[0xA];
    CardMenuWaitAOrBChild *child;
} CardMenuWaitAOrBObject;

typedef struct CardMenuWaitAOrBController {
    u8 pad_00[8];
    u32 flags;
} CardMenuWaitAOrBController;

extern CardMenuWaitAOrBController *pad_record_table[];
extern void save_display_fade_create(CardMenuWaitAOrBObject *object, int mode);
extern void save_display_draw_blinking_cursor(void *resource);

void card_menu_wait_a_or_b(CardMenuWaitAOrBObject *object)
{
    save_display_draw_blinking_cursor(object->child->resource);

    if ((pad_record_table[0]->flags & 0x300) != 0) {
        save_display_fade_create(object, 1);
        object->state = 12;
    }
}
