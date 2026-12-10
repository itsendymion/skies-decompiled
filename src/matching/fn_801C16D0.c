typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Entry {
    u8 pad_00[0x12];
    s8 value_12;
    u8 pad_13[0x11];
} Entry;

extern Entry ship_cannon_records[];
extern int item_category(int id);

int ship_cannon_slot_kind(int id)
{
    if (item_category(id) != 5) {
        return -1;
    }
    return ship_cannon_records[(s16)id - 0x190].value_12;
}
