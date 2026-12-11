typedef signed int s32;
typedef unsigned char u8;

typedef struct {
    u8 pad;
    u8 value;
} ShipCommandPageEnter0Unk;

/*
 * Kind-0 init callback (ship_command_page_handlers[0]): clears the entry's byte 1.
 * Same body as ship_command_page_enter_1; the returned 2 is ignored by the caller.
 */
s32 ship_command_page_enter_0(ShipCommandPageEnter0Unk *arg0) {
    arg0->value = 0;

    return 2;
}
