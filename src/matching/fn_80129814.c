typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80129814Record {
    char pad_00[0x24];
    char name_24[1];
} Fn80129814Record;

typedef struct Fn80129814Child {
    char pad_00[0x1C8];
    Fn80129814Record *record_1C8;
} Fn80129814Child;

typedef struct Fn80129814Object {
    char pad_00[0x24];
    Fn80129814Child *child_24;
} Fn80129814Object;

typedef struct Fn80129814Values {
    s32 value_00;
    s32 value_04;
    s32 value_08;
    s32 value_0C;
} Fn80129814Values;

typedef struct Fn80129814Entry {
    Fn80129814Object *object_00;
    Fn80129814Values values_04;
} Fn80129814Entry;

extern char ship_crew_entries_full_message[];
extern char ship_crew_prefix[];
extern char lbl_8034A39C[8];
extern Fn80129814Entry ship_crew_entries[];
extern int ship_crew_entry_count;

extern void debug_print_compiled_out(char *format, ...);
extern int fn_8025EF48(const char *left, const char *right, u32 count);

void ship_crew_entry_register(Fn80129814Object *object)
{
    Fn80129814Entry *entry;
    Fn80129814Values *values;

    if (ship_crew_entry_count >= 8) {
        debug_print_compiled_out(ship_crew_entries_full_message);
    }
    if (fn_8025EF48(object->child_24->record_1C8->name_24, lbl_8034A39C, 7) == 0
        || fn_8025EF48(object->child_24->record_1C8->name_24, ship_crew_prefix, 7) == 0) {
        entry = &ship_crew_entries[ship_crew_entry_count];
        entry->object_00 = object;
        values = &entry->values_04;
        values->value_04 = 1000;
        values->value_08 = 1000;
        ship_crew_entry_count++;
    }
}
