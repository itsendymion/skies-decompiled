typedef unsigned short u16;

typedef struct Fn80129D40Inner {
    unsigned char pad[0x17A];
    u16 field_17A;
} Fn80129D40Inner;

typedef struct Fn80129D40Outer {
    unsigned char pad[0x24];
    Fn80129D40Inner *field_24;
} Fn80129D40Outer;

typedef struct Fn80129D40Entry {
    Fn80129D40Outer *field_0;
    unsigned char pad[0x10];
} Fn80129D40Entry;

extern char ship_search_error[];
extern Fn80129D40Entry ship_crew_entries[];
extern int ship_crew_entry_count;
extern int party_ship_id;

extern void debug_print_compiled_out(char *format, ...);

static inline Fn80129D40Entry *find_entry(int id, Fn80129D40Entry *entry, int count) {
    Fn80129D40Entry *found = 0;

    while (count > 0) {
        if (id == entry->field_0->field_24->field_17A) {
            found = entry;
        }
        entry++;
        count--;
    }

    return found;
}

Fn80129D40Entry *ship_crew_entry_find(int id) {
    Fn80129D40Entry *found;

    if (id == 0xFFFF) {
        id = party_ship_id;
    }

    found = find_entry(id, ship_crew_entries, ship_crew_entry_count);

    if (found == 0) {
        debug_print_compiled_out(ship_search_error, id);
    }

    return found;
}
