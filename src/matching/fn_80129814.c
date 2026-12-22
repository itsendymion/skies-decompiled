typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipCrewEntryRegisterRecord {
    char pad_00[0x24];
    char name_24[1];
} ShipCrewEntryRegisterRecord;

typedef struct ShipCrewEntryRegisterChild {
    char pad_00[0x1C8];
    ShipCrewEntryRegisterRecord *record_1C8;
} ShipCrewEntryRegisterChild;

typedef struct ShipCrewEntryRegisterObject {
    char pad_00[0x24];
    ShipCrewEntryRegisterChild *child_24;
} ShipCrewEntryRegisterObject;

typedef struct ShipCrewEntryRegisterValues {
    s32 value_00;
    s32 value_04;
    s32 value_08;
    s32 value_0C;
} ShipCrewEntryRegisterValues;

typedef struct ShipCrewEntryRegisterEntry {
    ShipCrewEntryRegisterObject *object_00;
    ShipCrewEntryRegisterValues values_04;
} ShipCrewEntryRegisterEntry;

extern char ship_crew_entries_full_message[];
extern char ship_crew_prefix[];
extern char ship_crew_prefix_b[8];
extern ShipCrewEntryRegisterEntry ship_crew_entries[];
extern int ship_crew_entry_count;

extern void debug_print_compiled_out(char *format, ...);
extern int fn_8025EF48(const char *left, const char *right, u32 count);

void ship_crew_entry_register(ShipCrewEntryRegisterObject *object)
{
    ShipCrewEntryRegisterEntry *entry;
    ShipCrewEntryRegisterValues *values;

    if (ship_crew_entry_count >= 8) {
        debug_print_compiled_out(ship_crew_entries_full_message);
    }
    if (fn_8025EF48(object->child_24->record_1C8->name_24, ship_crew_prefix_b, 7) == 0
        || fn_8025EF48(object->child_24->record_1C8->name_24, ship_crew_prefix, 7) == 0) {
        entry = &ship_crew_entries[ship_crew_entry_count];
        entry->object_00 = object;
        values = &entry->values_04;
        values->value_04 = 1000;
        values->value_08 = 1000;
        ship_crew_entry_count++;
    }
}
