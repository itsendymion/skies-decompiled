typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8019E5F0Child {
    u8 pad_000[0x20C];
    void *resource;
} Fn8019E5F0Child;

typedef struct Fn8019E5F0Object {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1A[0xA];
    Fn8019E5F0Child *child;
} Fn8019E5F0Object;

typedef struct Fn8019E5F0Controller {
    u8 pad_00[8];
    u32 flags;
} Fn8019E5F0Controller;

extern Fn8019E5F0Controller *pad_record_table[];
extern void save_display_fade_create(Fn8019E5F0Object *object, int mode);
extern void save_display_draw_blinking_cursor(void *resource);

void card_menu_wait_a_or_b(Fn8019E5F0Object *object)
{
    save_display_draw_blinking_cursor(object->child->resource);

    if ((pad_record_table[0]->flags & 0x300) != 0) {
        save_display_fade_create(object, 1);
        object->state = 12;
    }
}
