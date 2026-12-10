typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8019EDEC {
    unsigned char pad_00[0x19];
    u8 state_19;
} Fn8019EDEC;

typedef struct Fn8019EDECController {
    unsigned char pad_00[0x08];
    u32 flags_08;
} Fn8019EDECController;

extern Fn8019EDECController *pad_record_table[];

extern void card_menu_set_help_text(void *object, u8 index);
extern int card_menu_any_display_animating(void *owner);

void card_menu_state_settle_then_choose(Fn8019EDEC *self) {
    if (card_menu_any_display_animating(self) == 0 || (pad_record_table[0]->flags_08 & 0x200) != 0) {
        card_menu_set_help_text(self, 5);
        self->state_19 = 8;
    }
}
