typedef int s32;
typedef unsigned int u32;

typedef struct BattleModelRecordFirstChunkItemChild {
    u32 field_0;
    s32 field_4;
} BattleModelRecordFirstChunkItemChild;

typedef struct BattleModelRecordFirstChunkItemRecord {
    char pad_0[0x14];
    BattleModelRecordFirstChunkItemChild *child;
    char pad_18[0x50];
} BattleModelRecordFirstChunkItemRecord;

typedef struct BattleModelRecordFirstChunkItemRoot {
    char pad_0[4];
    BattleModelRecordFirstChunkItemRecord *records;
} BattleModelRecordFirstChunkItemRoot;

/* Stores records[index].child->field_4 into *out, unless record 0's child
   word 0 is zero. */
void battle_model_record_first_chunk_item(BattleModelRecordFirstChunkItemRoot *root, s32 *out, s32 index) {
    BattleModelRecordFirstChunkItemRecord *records = root->records;

    /* Retail tests record 0, not record `index`. */
    if (records->child->field_0 == 0) {
        return;
    }

    *out = records[index].child->field_4;
}
