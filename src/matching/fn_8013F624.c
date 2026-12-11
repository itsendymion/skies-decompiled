typedef signed int s32;
typedef unsigned char u8;

typedef struct {
    u8 pad;
    u8 value;
} ShipCommandPageEnter1Unk;

/*
 * Kind-1 init callback (ship_command_page_handlers[1]): clears the entry's byte 1.
 * The caller (ship_command_entry_menu) ignores the returned 2; ship_command_page_enter_0 is identical.
 */
s32 ship_command_page_enter_1(ShipCommandPageEnter1Unk *arg0) {
    arg0->value = 0;

    return 2;
}
