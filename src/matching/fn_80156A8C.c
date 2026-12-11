typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShipEntryIndexByIdObject {
    u32 identifier_00;
    u32 flags_04;
    u32 owner_08;
    u32 state_0C;
    u32 mode_10;
    u32 type_14;
    u32 status_18;
    u32 data_1C;
    u32 runtime_20;
    void *payload_24;
} ShipEntryIndexByIdObject;

typedef struct ShipEntryIndexByIdEntry {
    ShipEntryIndexByIdObject *object_00;
    u32 state_04;
    u32 flags_08;
    u32 owner_0C;
    u32 mode_10;
} ShipEntryIndexByIdEntry;

#define FN80156A8C_PAYLOAD_ID(payload) \
    (*(u16 *)((u8 *)(payload) + 0x17A))

extern ShipEntryIndexByIdEntry ship_crew_entries[];
extern int ship_crew_entry_count;
extern char ship_entry_not_found_message[];

extern int debug_print_compiled_out(const char *format, ...);

int ship_entry_index_by_id(int identifier)
{
    int index;

    for (index = 0; index < ship_crew_entry_count; index++) {
        if (identifier ==
            FN80156A8C_PAYLOAD_ID(ship_crew_entries[index].object_00->payload_24)) {
            return index;
        }
    }

    debug_print_compiled_out(ship_entry_not_found_message, identifier);
    return -1;
}
