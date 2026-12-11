typedef signed int s32;
typedef unsigned char u8;

typedef struct CardMenuStateFormattingChild {
    unsigned char pad_00[0x04];
    u8 index_04;
} CardMenuStateFormattingChild;

typedef struct CardMenuStateFormattingRecord {
    unsigned char pad_00[0x19];
    u8 state_19;
    unsigned char pad_1a[0x0a];
    CardMenuStateFormattingChild *child_24;
} CardMenuStateFormattingRecord;

extern s32 memory_card_format_step(u8 index, s32 *result);
extern void save_display_fade_create(CardMenuStateFormattingRecord *self, s32 mode);
extern void card_menu_set_help_text(void *object, u8 index);
extern void menu_sound_play(s32 value);

void card_menu_state_formatting(CardMenuStateFormattingRecord *self) {
    s32 result;
    u8 slot;

    if (memory_card_format_step(self->child_24->index_04, &result) != 0) {
        if (result == 0) {
            save_display_fade_create(self, 1);
            card_menu_set_help_text(self, 0x17);
            menu_sound_play(0x15);
        } else {
            if (result == -3) {
                slot = 0x18;
            } else {
                slot = (u8)(self->child_24->index_04 + 0x19);
            }
            card_menu_set_help_text(self, slot);
            menu_sound_play(3);
        }
        self->state_19 = 0x1b;
    }
}
