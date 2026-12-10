typedef unsigned char u8;

typedef struct Owner {
    u8 pad_00[0x24];
    void** slot_24;
} Owner;

typedef struct Record {
    u8 bytes[0x78];
} Record;

extern Owner* field_menu_root;
extern Record menu_page_records[];

void field_menu_select_screen_record(int index) {
    field_menu_root->slot_24[0] = &menu_page_records[index];
}
