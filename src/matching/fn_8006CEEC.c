typedef int s32;
typedef unsigned int u32;

typedef struct Fn8006CEECValues {
    u32 count;
    s32 values[1];
} Fn8006CEECValues;

typedef struct Fn8006CEECRecord {
    char pad_00[0x1C];
    Fn8006CEECValues *values;
    char pad_20[0x48];
} Fn8006CEECRecord;

typedef struct Fn8006CEECRoot {
    char pad_00[4];
    Fn8006CEECRecord *records;
} Fn8006CEECRoot;

/* Reads values[value_index] of record `record_index`'s value block (+0x1C)
   into *out; returns 0 when value_index is out of range, else 1. */
s32 battle_model_record_read_chunk_value(
    Fn8006CEECRoot *root,
    s32 *out,
    u32 value_index,
    s32 record_index
) {
    Fn8006CEECValues *values = root->records[record_index].values;

    if (value_index >= values->count) {
        return 0;
    }

    *out = values->values[value_index];
    return 1;
}
