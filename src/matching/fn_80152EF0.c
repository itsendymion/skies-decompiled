typedef struct ShipCannonDisplayInitRecord {
    char pad0[0x34];
    void *field34;
    char pad38[0x4];
    void *field3c;
    char pad40[0x10];
    void *field50;
    char pad54[0x4];
    void *field58;
    char pad5c[0x10];
    void *field6c;
} ShipCannonDisplayInitRecord;

extern void *memset(void *dest, int value, unsigned long count);
extern void *ship_id_range_reserve_30(void);
extern void *ship_emitter_allocate(void);

/* Initialises a 0x70-byte cannon display control: zero it, reserve four
 * 30-unit id ranges (ship_id_range_reserve_30) and attach a fresh 0x54-byte block. */
void ship_cannon_display_init(ShipCannonDisplayInitRecord *self) {
    memset(self, 0, 0x70);
    /* ship_id_range_reserve_30 returns an integer range start, not a pointer */
    self->field3c = ship_id_range_reserve_30();
    self->field34 = ship_id_range_reserve_30();
    self->field50 = ship_id_range_reserve_30();
    self->field58 = ship_id_range_reserve_30();
    self->field6c = ship_emitter_allocate();
}
