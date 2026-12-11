typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ChunkEditFindNextChunkRecords {
    s16 *primary_00;
    s16 *secondary_04;
} ChunkEditFindNextChunkRecords;

typedef struct ChunkEditFindNextChunkInput {
    u8 pad_00[4];
    ChunkEditFindNextChunkRecords *records_04;
} ChunkEditFindNextChunkInput;

s32 chunk_edit_find_next_chunk(u8 kind, ChunkEditFindNextChunkInput *input, s16 **out, s16 **next_out, s8 restart, u8 lo, u8 hi) {
    ChunkEditFindNextChunkRecords *records;
    s16 *record;
    s16 code;
    u16 count;
    u8 step;
    u8 c;
    u8 found;
    s32 swapped;

    step = 1;
    found = 0;
    records = input->records_04;
    swapped = 0;
    if (records == 0) {
        *out = 0;
        return 0;
    }
    if (restart != 0) {
        if (kind >= 0x20 && kind < 0x38) {
            record = records->primary_00;
            swapped = 1;
        } else {
            record = records->secondary_04;
            swapped = 0;
        }
    } else {
        record = *out;
    }
    if (record == 0) {
        return 0;
    }
    if (kind >= 0x20 && kind < 0x38) {
        step = 2;
    }
    if (swapped) {
        code = record[1];
    } else {
        code = record[0];
    }
    while ((code & 0xFF) != 0xFF) {
        if (swapped) {
            count = record[0];
            code = record[1];
            record += 2;
        } else {
            count = record[1];
            code = record[0];
            record += 2;
        }
        if (lo < hi) {
            c = code;
            if (lo <= c && hi >= c) {
                *out = record - 2;
                found = 1;
            }
        } else if ((u8)code == kind) {
            *out = record - 2;
            found = 1;
        }
        if (step > 1) {
            return 0;
        }
        c = code;
        if (c < 1) {
            record -= 1;
        } else if (c < 8) {
            record -= 1;
        } else if (c >= 0x10) {
            count *= step;
            while (count != 0) {
                record += 1;
                count--;
            }
        }
        if (found) {
            *next_out = record;
            return 1;
        }
    }
    *out = 0;
    *next_out = 0;
    return 0;
}
