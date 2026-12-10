typedef signed int s32;
typedef unsigned char u8;

typedef struct TableEntry {
    u8 pad_00[8];
    u8 *data;
} TableEntry;

typedef struct Record {
    u8 pad_00[0x34];
    float value_34;
    float value_38;
    float value_3C;
    float value_40;
} Record;

extern TableEntry ship_route_table[];

extern void ship_table_record_copy_to_live(s32 table_index, s32 record_index);
extern void ship_grid_store_four_bytes(s32 table_index, s32 record_index,
                       s32 value_0, s32 value_1, s32 value_2, s32 value_3);

void ship_table_record_refresh_bytes(s32 table_index, s32 record_index) {
    Record *record;

    ship_table_record_copy_to_live(table_index, record_index);
    record = (Record *)(ship_route_table[table_index].data +
                        record_index * 0x58);
    ship_grid_store_four_bytes(table_index, record_index,
                (s32)record->value_34,
                (s32)record->value_38,
                (s32)record->value_3C,
                (s32)record->value_40);
}
