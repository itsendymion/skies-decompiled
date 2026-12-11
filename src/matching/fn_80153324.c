typedef struct ShipSmodeReadBytesEntry {
    void *field0;
    signed char field4;
    signed char field5;
    signed char field6;
    signed char pad7[3];
    signed char fieldA;
} ShipSmodeReadBytesEntry;

extern ShipSmodeReadBytesEntry *ship_smode_records[];
extern char ship_smode_error[];
extern void ship_diagnostic_format(char *message, int index);

/* Reads signed bytes +5, +6 and +0x0A of "smode" entry `index`.
 * An over-range index is reported but still used. */
void ship_smode_read_bytes(int index, int *out5, int *out6, int *outA) {
    if (index > 0x1a) {
        /* "smode over %d"; no clamp or return follows */
        ship_diagnostic_format(ship_smode_error, index);
    }

    *out5 = ship_smode_records[index]->field5;
    *out6 = ship_smode_records[index]->field6;
    *outA = ship_smode_records[index]->fieldA;
}
