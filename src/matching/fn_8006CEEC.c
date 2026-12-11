typedef int s32;
typedef unsigned int u32;

typedef struct BattleModelRecordReadChunkValueValues {
    u32 count;
    s32 values[1];
} BattleModelRecordReadChunkValueValues;

typedef struct BattleModelRecordReadChunkValueRecord {
    char pad_00[0x1C];
    BattleModelRecordReadChunkValueValues *values;
    char pad_20[0x48];
} BattleModelRecordReadChunkValueRecord;

typedef struct BattleModelRecordReadChunkValueRoot {
    char pad_00[4];
    BattleModelRecordReadChunkValueRecord *records;
} BattleModelRecordReadChunkValueRoot;

/* Reads values[value_index] of record `record_index`'s value block (+0x1C)
   into *out; returns 0 when value_index is out of range, else 1. */
s32 battle_model_record_read_chunk_value(
    BattleModelRecordReadChunkValueRoot *root,
    s32 *out,
    u32 value_index,
    s32 record_index
) {
    BattleModelRecordReadChunkValueValues *values = root->records[record_index].values;

    if (value_index >= values->count) {
        return 0;
    }

    *out = values->values[value_index];
    return 1;
}
