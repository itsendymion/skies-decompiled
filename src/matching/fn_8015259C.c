typedef struct ShipGunDisplayInitRecord {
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
} ShipGunDisplayInitRecord;

extern void *memset(void *dest, int value, unsigned long count);
/* ship_id_range_reserve_30 is defined `int ship_id_range_reserve_30(void)`: it reserves 0x1E ids from
   the counter ship_next_id_range and returns the first one. The `void *` result
   and fields here are word-sized carriers for that id. */
extern void *ship_id_range_reserve_30(void);
extern void *ship_emitter_allocate(void);

void ship_gun_display_init(ShipGunDisplayInitRecord *self) {
    memset(self, 0, 0x70);
    self->field3c = ship_id_range_reserve_30();
    self->field34 = ship_id_range_reserve_30();
    self->field50 = ship_id_range_reserve_30();
    self->field58 = ship_id_range_reserve_30();
    self->field6c = ship_emitter_allocate();
}
