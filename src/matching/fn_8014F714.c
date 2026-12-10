typedef signed char s8;
typedef unsigned char u8;

struct Struct8014F714 {
    u8 unk0[0x28];
    s8 flag;
    u8 pending;
};

/* Marks the block pending (+0x29) unless its +0x28 flag is set. */
void ship_record_mark_pending(struct Struct8014F714 *self) {
    if (self->flag != 0) {
        return;
    }

    self->pending = 1;
}
