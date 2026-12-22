typedef signed char s8;
typedef unsigned char u8;
typedef struct Entry { int id; int offset; } Entry;
extern void *encounter_data;
extern char script_record_missing_message[];
extern void debug_print_compiled_out(const char *, ...);
static inline u8 *find_record(Entry *table, int id)
{
    int i;
    u8 *base = encounter_data;
    for (i = 0; i < 84; i++, table++) {
        if (table->id == id) return base + table->offset;
    }
    debug_print_compiled_out(script_record_missing_message);
    return 0;
}
int resource_group_ids_all_status_one(int group_index)
{
    Entry *table = encounter_data;
    s8 *group = (s8 *)table + 0x2A0 + group_index * 10;
    int i;
    for (i = 0; i < 8; i++) {
        int id = group[i + 2];
        if (id == -1) break;
        if ((int)find_record(table, id)[0x15] != 1) return 0;
    }
    return 1;
}
