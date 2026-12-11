typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ShipDisplaySlotsRebuildTable {
    u8 pad_00[0x17A];
    u16 active_17A;
} ShipDisplaySlotsRebuildTable;

typedef struct ShipDisplaySlotsRebuildOwner {
    u8 pad_00[0x24];
    ShipDisplaySlotsRebuildTable *table_24;
} ShipDisplaySlotsRebuildOwner;

typedef struct ShipDisplaySlotsRebuildEntry {
    ShipDisplaySlotsRebuildOwner *owner_00;
    u8 pad_04[0x0C];
    s32 index_10;
} ShipDisplaySlotsRebuildEntry;

extern ShipDisplaySlotsRebuildEntry ship_crew_entries[];
extern void *ship_command_pool_head[];
extern s32 ship_crew_entry_count;

extern s32 ship_status_counter_positive(s32 mode, void *data, s32 kind);
extern void ship_display_slot_add_status(s16 slot, u16 flags);
extern void ship_display_slot_set_mode(s16 slot, s32 value);
extern void ship_display_slot_show(s16 slot);

void ship_display_slots_rebuild(void)
{
    s32 i;
    s32 count;
    u16 flags;
    s32 slot;

    count = 0;
    for (i = 0; i < ship_crew_entry_count; i++) {
        flags = 0;
        if (ship_crew_entries[i].owner_00->table_24->active_17A == 0) {
            ship_status_counter_positive(0, 0, 2);
            ship_status_counter_positive(0, 0, 3);
            ship_status_counter_positive(0, 0, 8);
            ship_status_counter_positive(0, 0, 0xC);
        } else {
            if (ship_status_counter_positive(1, ship_command_pool_head[ship_crew_entries[i].index_10], 2) != 0) {
                flags |= 0x400;
            }
            if (ship_status_counter_positive(1, ship_command_pool_head[ship_crew_entries[i].index_10], 3) != 0) {
                flags |= 0x200;
            }
            if (ship_status_counter_positive(1, ship_command_pool_head[ship_crew_entries[i].index_10], 8) != 0) {
                flags |= 0x80;
            }
            if (ship_status_counter_positive(1, ship_command_pool_head[ship_crew_entries[i].index_10], 0xC) != 0) {
                flags |= 0x20;
            }
            slot = count + 1;
            count++;
            ship_display_slot_add_status(slot, flags);
            ship_display_slot_set_mode(slot, 1);
            ship_display_slot_show(slot);
        }
    }
}
