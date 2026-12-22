typedef unsigned char u8;

typedef struct CardMenuTaskObject {
    u8 pad_00[0x19];
    u8 state_19;
} CardMenuTaskObject;

typedef void (*Fn8019E248Handler)(CardMenuTaskObject *object);

extern int reset_in_progress;
extern Fn8019E248Handler card_menu_states[];

void card_menu_task(CardMenuTaskObject *object) {
    if (reset_in_progress != 0) {
        object->state_19 = 0x1F;
    }

    card_menu_states[object->state_19](object);
}
