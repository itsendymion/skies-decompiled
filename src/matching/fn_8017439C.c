typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SearchSlotScreenResetTarget {
    u32 flags_00;
    u32 field_04;
    u32 pad_08;
    u32 field_0C;
    u8 pad_10[0x34];
    u32 field_44;
    u32 pad_48;
    u32 field_4C;
    u8 pad_50[0x1C];
    u32 field_6C;
} SearchSlotScreenResetTarget;

typedef struct SearchSlotScreenResetOwner {
    u8 pad_00[0x24];
    SearchSlotScreenResetTarget **slot_24;
} SearchSlotScreenResetOwner;

extern SearchSlotScreenResetOwner *field_menu_root;

extern int field_menu_two_state_mode_word(void);
extern void menu_record_set_five_flags(u32 *target, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                        s8 arg5);

void search_slot_screen_reset(void) {
    u32 field_0C;
    u32 field_4C;
    SearchSlotScreenResetTarget *target = field_menu_root->slot_24[0];

    switch (field_menu_two_state_mode_word()) {
    case 0:
        field_0C = 0x3F;
        field_4C = 0xF;
        break;
    case 1:
        field_0C = 0xFF;
        field_4C = 0x7FF;
        break;
    }

    target->field_0C = field_0C;
    target->field_4C = field_4C;
    menu_record_set_five_flags(&target->flags_00, 1, 0, 0, 0, 1);
    target->field_6C = 6;
    target->field_04 = 0;
    target->field_44 = 0;
}
