typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GroundHeightsAboveBelowRecord {
    void *allocation_00;
    u8 pad_04[4];
    u16 selector_08;
    u8 pad_0A[6];
} GroundHeightsAboveBelowRecord;

typedef struct GroundHeightsAboveBelowResult {
    u8 pad_00[0x14];
    s16 status_14;
    s16 status_16;
    u8 pad_18[0x0C];
} GroundHeightsAboveBelowResult;

extern s16 collision_pools_registered;
extern GroundHeightsAboveBelowRecord *collision_pool_table;
extern void ground_pool_scan_heights(GroundHeightsAboveBelowRecord *record, GroundHeightsAboveBelowResult *result,
                        s32 count);

s32 ground_heights_above_below(u32 selector, GroundHeightsAboveBelowResult *result, s32 count)
{
    GroundHeightsAboveBelowRecord *record;
    s32 active;
    s32 found;
    GroundHeightsAboveBelowResult *cursor;
    s32 remaining;

    cursor = result;
    remaining = count;

    if (remaining <= 0) {
        return 0;
    }
    do {
        cursor->status_16 = 0;
        remaining--;
        cursor->status_14 = 0;
        cursor++;
    } while (remaining > 0);

    selector = (u16)selector;
    record = collision_pool_table;
    active = collision_pools_registered;
    found = 0;

    if (selector == 0xFFFF) {
        do {
            if (record->allocation_00 != 0) {
                ground_pool_scan_heights(record, result, count);
                found = 1;
                active--;
            }
            record++;
        } while (active > 0);
    } else {
        do {
            if (record->allocation_00 != 0 &&
                selector == record->selector_08) {
                ground_pool_scan_heights(record, result, count);
                found = 1;
                break;
            }
            record++;
        } while (active > 0);
    }

    return found;
}
