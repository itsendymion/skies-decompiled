typedef signed int s32;
typedef unsigned char u8;

typedef struct {
    u8 pad;
    u8 value;
} Unk8013D3F0;

/* Command-page enter handler, ship_command_page_handlers[3]: reset the page step byte
   +1 and return 2. */
s32 ship_command_page_enter_3(Unk8013D3F0 *arg0) {
    arg0->value = 0;

    return 2;
}
