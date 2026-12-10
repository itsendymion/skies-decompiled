typedef unsigned int size_t;
typedef unsigned char u8;

typedef struct Fn80157E54TableEntry {
    char pad_00[8];
    u8 *data;
} Fn80157E54TableEntry;

extern Fn80157E54TableEntry ship_live_route_table[];
extern Fn80157E54TableEntry ship_route_table[];
extern void *memcpy(void *dest, const void *src, size_t count);

/*
 * Copies record `record_index` (0x58 bytes) of table `table_index` from
 * ship_route_table into the live table ship_live_route_table.
 */
void ship_table_record_copy_to_live(int table_index, int record_index) {
    int offset = record_index * 0x58;

    memcpy(ship_live_route_table[table_index].data + offset,
           ship_route_table[table_index].data + offset,
           0x58);
}
