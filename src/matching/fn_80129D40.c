typedef unsigned short u16;

typedef struct ShipCrewEntryFindInner {
    unsigned char pad[0x17A];
    u16 field_17A;
} ShipCrewEntryFindInner;

typedef struct ShipCrewEntryFindOuter {
    unsigned char pad[0x24];
    ShipCrewEntryFindInner *field_24;
} ShipCrewEntryFindOuter;

typedef struct ShipCrewEntryFindEntry {
    ShipCrewEntryFindOuter *field_0;
    unsigned char pad[0x10];
} ShipCrewEntryFindEntry;

extern char ship_search_error[];
extern ShipCrewEntryFindEntry ship_crew_entries[];
extern int ship_crew_entry_count;
extern int party_ship_id;

extern void debug_print_compiled_out(char *format, ...);

static inline ShipCrewEntryFindEntry *find_entry(int id, ShipCrewEntryFindEntry *entry, int count) {
    ShipCrewEntryFindEntry *found = 0;

    while (count > 0) {
        if (id == entry->field_0->field_24->field_17A) {
            found = entry;
        }
        entry++;
        count--;
    }

    return found;
}

ShipCrewEntryFindEntry *ship_crew_entry_find(int id) {
    ShipCrewEntryFindEntry *found;

    if (id == 0xFFFF) {
        id = party_ship_id;
    }

    found = find_entry(id, ship_crew_entries, ship_crew_entry_count);

    if (found == 0) {
        debug_print_compiled_out(ship_search_error, id);
    }

    return found;
}
