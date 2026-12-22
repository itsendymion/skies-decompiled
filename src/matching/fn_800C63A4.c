typedef unsigned short u16;
typedef unsigned int u32;

typedef struct FloorFlagTriggerSetupRecord {
    u32 kind_00;
    char pad_04[0x20];
    u32 value_24;
} FloorFlagTriggerSetupRecord;

typedef struct FloorFlagTriggerSetupItem {
    char pad_00[0x04];
    u32 id_04;
    char pad_08[0x08];
    FloorFlagTriggerSetupRecord *record_10;
} FloorFlagTriggerSetupItem;

typedef struct FloorFlagTriggerSetupObject {
    char pad_00[0x1B8];
    void *handle_1B8;
    char pad_1BC[0x0C];
    FloorFlagTriggerSetupItem *item_1C8;
    char pad_1CC[0x70];
    u32 value_23C;
} FloorFlagTriggerSetupObject;

extern char floor_flag_trigger_setup_message1[];
extern char floor_flag_trigger_setup_message2[];

extern void *ground_probe_state_new(int arg0, int arg1, int arg2);
extern void debug_print_compiled_out(const char *format, ...);

int floor_flag_trigger_setup(FloorFlagTriggerSetupObject *object)
{
    int result = 0;
    FloorFlagTriggerSetupItem *item = object->item_1C8;
    FloorFlagTriggerSetupRecord *record;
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
                    debug_print_compiled_out(floor_flag_trigger_setup_message1, item->id_04, value);
                }
            } else {
                debug_print_compiled_out(floor_flag_trigger_setup_message2, item->id_04);
            }
        }
    }
    return result;
}
