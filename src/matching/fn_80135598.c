typedef unsigned char u8;

extern u8 shared_party_record[];

/* Return the shared party record shared_party_record (0x348 bytes; the first four
   signed bytes are the slot list, negative = free). */
u8 *ship_party_record(void) {
    return shared_party_record;
}
