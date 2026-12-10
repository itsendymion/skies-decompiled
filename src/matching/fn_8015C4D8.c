typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct SourceEntry {
    u8 state_00[0x1C];
    s32 halfword_table_index;
    s32 resource;
    s32 value_24;
    s32 value_28;
    s32 value_2C;
    s32 value_30;
    u8 state_34[0x14];
    s32 optional_index;
    s32 optional_value_4C;
    s32 optional_value_50;
    s32 optional_value_54;
} SourceEntry;

typedef struct ResourceInfo {
    u8 state_00[0x10];
    s32 byte_table_index;
} ResourceInfo;

extern SourceEntry *ship_route_entry;
extern s32 ship_rounds_per_turn;
extern u8 *ship_battle_table;
extern s32 ship_command_pool_head[];
extern s32 ship_entry_row_values[];

extern ResourceInfo *ship_crew_entry_find(s32 resource);

void ship_side_entries_to_table(void)
{
    s32 destination_offset;
    SourceEntry *entry;
    s32 i;

    i = 0;
    destination_offset = 0;
    entry = ship_route_entry;

    while (i < ship_rounds_per_turn) {
        ResourceInfo *resource = ship_crew_entry_find(entry->resource);

        ship_battle_table[destination_offset + 0x54] =
            ship_command_pool_head[resource->byte_table_index];
        *(s16 *)(ship_battle_table + destination_offset + 0x30) =
            ship_entry_row_values[entry->halfword_table_index];
        *(s16 *)(ship_battle_table + destination_offset + 0x32) = entry->value_24;
        *(s16 *)(ship_battle_table + destination_offset + 0x34) = entry->value_2C;
        *(s16 *)(ship_battle_table + destination_offset + 0x36) = entry->value_28;
        *(s16 *)(ship_battle_table + destination_offset + 0x38) = entry->value_30;

        if (entry->optional_index != -1) {
            ship_battle_table[destination_offset + 0x52] = entry->optional_index;
            *(s16 *)(ship_battle_table + destination_offset + 0x58) =
                entry->optional_value_4C;
            *(s16 *)(ship_battle_table + destination_offset + 0x5E) =
                entry->optional_value_50;
            ship_battle_table[destination_offset + 0x5A] =
                entry->optional_value_54;
        }

        entry++;
        destination_offset += 0x3E;
        i++;
    }
}
