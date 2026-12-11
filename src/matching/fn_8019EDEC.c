typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CardMenuStateSettleThenChooseRecord {
    unsigned char pad_00[0x19];
    u8 state_19;
} CardMenuStateSettleThenChooseRecord;

typedef struct CardMenuStateSettleThenChooseController {
    unsigned char pad_00[0x08];
    u32 flags_08;
} CardMenuStateSettleThenChooseController;

extern CardMenuStateSettleThenChooseController *pad_record_table[];

extern void card_menu_set_help_text(void *object, u8 index);
extern int card_menu_any_display_animating(void *owner);

void card_menu_state_settle_then_choose(CardMenuStateSettleThenChooseRecord *self) {
    if (card_menu_any_display_animating(self) == 0 || (pad_record_table[0]->flags_08 & 0x200) != 0) {
        card_menu_set_help_text(self, 5);
        self->state_19 = 8;
    }
}
