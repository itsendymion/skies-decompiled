typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn800C63A4Record {
    u32 kind_00;
    char pad_04[0x20];
    u32 value_24;
} Fn800C63A4Record;

typedef struct Fn800C63A4Item {
    char pad_00[0x04];
    u32 id_04;
    char pad_08[0x08];
    Fn800C63A4Record *record_10;
} Fn800C63A4Item;

typedef struct Fn800C63A4Object {
    char pad_00[0x1B8];
    void *handle_1B8;
    char pad_1BC[0x0C];
    Fn800C63A4Item *item_1C8;
    char pad_1CC[0x70];
    u32 value_23C;
} Fn800C63A4Object;

extern char lbl_802B13E0[];
extern char lbl_802B13F8[];

extern void *ground_probe_state_new(int arg0, int arg1, int arg2);
extern void debug_print_compiled_out(const char *format, ...);

int floor_flag_trigger_setup(Fn800C63A4Object *object)
{
    int result = 0;
    Fn800C63A4Item *item = object->item_1C8;
    Fn800C63A4Record *record;
    u32 value;

    if (item != 0) {
        record = item->record_10;
        if (record != 0) {
            if (record->kind_00 == 9) {
                value = record->value_24;
                if (value >= 0x600 && value <= 0x77F) {
                    object->value_23C = value;
                    object->handle_1B8 = ground_probe_state_new(0xFFFF, (u16)item->id_04, 2);
                    if (object->handle_1B8 != 0) {
                        result = 1;
                    }
                } else {
                    debug_print_compiled_out(lbl_802B13E0, item->id_04, value);
                }
            } else {
                debug_print_compiled_out(lbl_802B13F8, item->id_04);
            }
        }
    }
    return result;
}
