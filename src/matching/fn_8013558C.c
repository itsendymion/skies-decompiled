typedef unsigned char u8;

extern u8 ship_side_record_table[];

/* Return ship_side_record_table, four 0x10C-byte records that callers index
   themselves. */
u8 *ship_side_records(void) {
    return ship_side_record_table;
}
