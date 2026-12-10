typedef signed short s16;

typedef struct {
    char pad0[2];
    s16 kind;
    char pad4[0x14];
} Entry;

/* Returns the index of the first 0x18-byte action record of type 0, or -1
   when the type-3 terminator comes first. */
int battle_record_table_first_type0(Entry *entry) {
    int index = 0;

    for (;;) {
        s16 kind = entry->kind;

        if (kind == 3) {
            break;
        }

        if (kind == 0) {
            return index;
        }

        entry++;
        index++;
    }

    return -1;
}
