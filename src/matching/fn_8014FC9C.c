typedef signed int s32;
typedef unsigned short u16;

typedef struct Fn8014FC9CRecord {
    char pad_0[4];
    s32 index;
    char pad_8[4];
    s32 kind;
} Fn8014FC9CRecord;

typedef struct Fn8014FC9CSelf {
    char pad_0[0x2D8];
    s32 active;
} Fn8014FC9CSelf;

/* One-shot latch: for a kind-6 record with index -1, sets self->active (+0x2D8)
 * and returns 1 the first time; otherwise returns 0. */
int ship_gun_latch_no_index_event(Fn8014FC9CSelf *self, Fn8014FC9CRecord *record) {
    if (record->kind == 6 && record->index == -1 && self->active == 0) {
        self->active = 1;
        return 1;
    }

    return 0;
}
