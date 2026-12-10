typedef signed char s8;
typedef signed short s16;

typedef struct Entry80077D40 {
    s16 id;
    s8 count;
    unsigned char pad_03;
} Entry80077D40;

typedef struct State80077D40 {
    unsigned char pad_00[0x38];
    Entry80077D40 entries[0x50];
} State80077D40;

extern State80077D40 *party_spirit;

void battle_id_table_release(s16 id)
{
    Entry80077D40 *cursor;
    Entry80077D40 *base;
    int i;

    base = party_spirit->entries;
    i = 0;
    cursor = base;
    for (;;) {
        if (id == cursor->id) {
            base[i].count--;
            if (base[i].count > 0) {
                return;
            }
            base[i].id = -1;
            return;
        }
        i++;
        cursor++;
        if (i >= 0x50) {
            return;
        }
    }
}
