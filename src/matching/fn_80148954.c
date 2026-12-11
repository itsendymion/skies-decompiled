typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipScriptPublishParameterRecordValues {
    u32 record_index;
    s32 delta;
    s32 value_08;
    s32 value_0c;
    s32 value_10;
    s32 value_14;
    s32 value_18;
    s32 value_1c;
    u32 value_20;
    u16 value_24;
    u16 value_26;
    u16 value_28;
    u16 value_2a;
    f32 value_2c;
    f32 value_30;
    f32 value_34;
    f32 value_38;
    u16 value_3c;
    u16 value_3e;
} ShipScriptPublishParameterRecordValues;

typedef struct ShipScriptPublishParameterRecordRecord {
    s32 record_index;
    s32 delta;
    s32 value_08;
    s32 value_0c;
    s32 value_10;
    s32 value_14;
    s32 value_18;
    s32 value_1c;
    s32 value_20;
    s32 value_24;
    s32 value_28;
    s32 value_2c;
    s32 value_30;
    f32 value_34;
    f32 value_38;
    f32 value_3c;
    f32 value_40;
    u16 value_44;
    u16 value_46;
    u8 pad_48[0x10];
} ShipScriptPublishParameterRecordRecord;

typedef struct ShipScriptPublishParameterRecordTableEntry {
    s32 count;
    s32 total;
    ShipScriptPublishParameterRecordRecord *records;
} ShipScriptPublishParameterRecordTableEntry;

extern char ship_route_strings[];
extern ShipScriptPublishParameterRecordTableEntry ship_route_table[];
extern s32 ship_pending_route;
extern void debug_print_compiled_out(char *format, ...);
extern void ship_table_record_refresh_bytes(s32 table_index, s32 record_index);

void ship_script_publish_parameter_record(ShipScriptPublishParameterRecordValues *values)
{
    u32 record_index;
    s32 delta;
    s32 value_08;
    s32 value_0c;
    s32 value_10;
    s32 value_14;
    s32 value_18;
    s32 value_1c;
    u16 value_20;
    u16 value_24;
    u16 value_26;
    u16 value_28;
    u16 value_2a;
    char *message;

    message = ship_route_strings;
    record_index = values->record_index & 0xFFFF;
    value_20 = (u16)values->value_20;
    delta = values->delta;
    value_08 = values->value_08;
    value_0c = values->value_0c;
    value_10 = values->value_10;
    value_14 = values->value_14;
    value_18 = values->value_18;
    value_1c = values->value_1c;
    value_24 = values->value_24;
    value_26 = values->value_26;
    value_28 = values->value_28;
    value_2a = values->value_2a;

    if (ship_pending_route == -1) {
        debug_print_compiled_out(message + 0x1F4);
    }
    if (record_index >= 4) {
        debug_print_compiled_out(message + 0x234);
    }

    if (ship_route_table[ship_pending_route].records[record_index].record_index != -1) {
        debug_print_compiled_out(message + 0x254, ship_pending_route, record_index);
    }

    ship_route_table[ship_pending_route].records[record_index].record_index = record_index;
    ship_route_table[ship_pending_route].records[record_index].delta = delta;
    ship_route_table[ship_pending_route].records[record_index].value_08 = value_08;
    ship_route_table[ship_pending_route].records[record_index].value_0c = value_0c;
    ship_route_table[ship_pending_route].records[record_index].value_10 = value_10;
    ship_route_table[ship_pending_route].records[record_index].value_14 = value_14;
    ship_route_table[ship_pending_route].records[record_index].value_18 = value_18;
    ship_route_table[ship_pending_route].records[record_index].value_1c = value_1c;
    ship_route_table[ship_pending_route].records[record_index].value_20 = (s32)value_20;
    ship_route_table[ship_pending_route].records[record_index].value_24 = value_24;
    ship_route_table[ship_pending_route].records[record_index].value_28 = value_26;
    ship_route_table[ship_pending_route].records[record_index].value_2c = value_28;
    ship_route_table[ship_pending_route].records[record_index].value_30 = value_2a;
    ship_route_table[ship_pending_route].records[record_index].value_34 = values->value_2c;
    ship_route_table[ship_pending_route].records[record_index].value_38 = values->value_30;
    ship_route_table[ship_pending_route].records[record_index].value_3c = values->value_34;
    ship_route_table[ship_pending_route].records[record_index].value_40 = values->value_38;
    ship_route_table[ship_pending_route].records[record_index].value_44 = values->value_3c;
    ship_route_table[ship_pending_route].records[record_index].value_46 = values->value_3e;

    ship_route_table[ship_pending_route].count += 1;
    ship_route_table[ship_pending_route].total += delta;
    ship_table_record_refresh_bytes(ship_pending_route, record_index);
}
