typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80224588Record {
    void *allocation_00;
    u8 pad_04[4];
    u16 selector_08;
    u8 pad_0A[6];
} Fn80224588Record;

typedef struct Fn80224588Result {
    u8 pad_00[0x10];
    s16 status_10;
    u8 pad_12[0x06];
} Fn80224588Result;

extern s16 collision_pools_registered;
extern Fn80224588Record *collision_pool_table;
extern void ground_floor_in_pool(Fn80224588Record *record,
                        Fn80224588Result *result, s32 count);

s32 ground_heights_below(u32 selector, Fn80224588Result *result, s32 count)
{
    Fn80224588Result *cursor;
    Fn80224588Record *record;
    s32 active;
    s32 found;
    s32 remaining;

    cursor = result;
    remaining = count;
    if (remaining <= 0) {
        return 0;
    }
    do {
        remaining--;
        cursor->status_10 = 0;
        cursor++;
    } while (remaining > 0);

    selector = (u16)selector;
    record = collision_pool_table;
    active = collision_pools_registered;
    found = 0;

    if (selector == 0xFFFF) {
        do {
            if (record->allocation_00 != 0) {
                ground_floor_in_pool(record, result, count);
                found = 1;
                active--;
            }
            record++;
        } while (active > 0);
    } else {
        do {
            if (record->allocation_00 != 0 &&
                selector == record->selector_08) {
                ground_floor_in_pool(record, result, count);
                found = 1;
                break;
            }
            record++;
        } while (active > 0);
    }

    return found;
}
