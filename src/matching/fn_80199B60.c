typedef unsigned char u8;

typedef struct FieldMenuFillPartyDescriptorDescriptor {
    void *field_00;
    void *field_04;
    void *field_08;
    u8 field_0c;
} FieldMenuFillPartyDescriptorDescriptor;

extern u8 party_derived_stats[];
extern u8 game_progress[];
extern FieldMenuFillPartyDescriptorDescriptor menu_screen_table;

void field_menu_fill_party_descriptor(void) {
    menu_screen_table.field_0c = party_derived_stats[0x2d4];
    menu_screen_table.field_00 = &game_progress[0x328];
    menu_screen_table.field_04 = &game_progress[0x1568];
    menu_screen_table.field_08 = &party_derived_stats[0x2dc];
}
