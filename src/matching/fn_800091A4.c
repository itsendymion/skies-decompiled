typedef signed short s16;
typedef unsigned int u32;

extern void battle_record_dispatch_packed_key(u32 arg0, s16* arg1);

/* Dispatches a record by its packed (second << 16 | first) key unless
   the first halfword is negative. */
void battle_record_dispatch_unless_negative(s16* arg0) {
    s16 first = arg0[0];
    s16 second = arg0[1];

    if (first >= 0) {
        battle_record_dispatch_packed_key((second << 16) | first, arg0);
    }
}
