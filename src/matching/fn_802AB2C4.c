typedef unsigned int u32;
typedef signed int s32;

typedef struct RecordOwner {
    u32 *records;
    void *child;
} RecordOwner;

extern s32 chunk_scan_weighted_seen;
extern void chunk_scan_flagged_strip(void *child);

s32 chunk_scan_weighted_vertices(RecordOwner *owner)
{
    u32 word;
    u32 *record;
    u32 count;

    if (owner->records != 0) {
        record = owner->records;
        while (((word = record[0]) & 0xFF) != 0xFF) {
            count = word >> 16;
            record += 2;
            if ((s32)(word & 0xFF) == 0x2C) {
                chunk_scan_weighted_seen = 1;
            }
            record += count - 1;
        }
    }
    if (owner->child != 0) {
        chunk_scan_flagged_strip(owner->child);
    }
    return 0;
}
