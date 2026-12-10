typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn801570BCObject {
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
} Fn801570BCObject;

typedef struct Fn801570BCEntry {
    Fn801570BCObject *object_00;
    u32 state_04;
    u32 flags_08;
    u32 owner_0C;
    u32 mode_10;
} Fn801570BCEntry;

#define FN801570BC_PAYLOAD_ID(payload) \
    (*(u16 *)((u8 *)(payload) + 0x17A))

extern Fn801570BCEntry ship_crew_entries[];
extern int ship_crew_entry_count;
extern void *ship_route_pending_values[2];
extern int ship_route_sources_applied;
extern char ship_entry_not_found_message[];

extern int debug_print_compiled_out(const char *format, ...);

static inline int FindEntryIndex(int id)
{
    int index;

    for (index = 0; index < ship_crew_entry_count; index++) {
        if (id ==
            FN801570BC_PAYLOAD_ID(ship_crew_entries[index].object_00->payload_24)) {
            return index;
        }
    }

    debug_print_compiled_out(ship_entry_not_found_message, id);
    return -1;
}

void ship_entry_register_value(int id, void *value)
{
    int index = FindEntryIndex(id);

    ship_route_pending_values[index] = value;
    ship_route_sources_applied = 0;
}
