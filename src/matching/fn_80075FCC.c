typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    char pad_00[0x08];
    u32 flags_08;
    char pad_0C[0x0C];
} BattleCharacterRecordFlag80000Record;

typedef struct {
    char pad_00[0xDC];
    BattleCharacterRecordFlag80000Record *records_DC;
    char pad_E0[0x04];
    s16 index_E4;
} BattleCharacterRecordFlag80000Inner;

typedef struct {
    char pad_00[0x4C];
    BattleCharacterRecordFlag80000Inner *inner_4C;
} BattleCharacterRecordFlag80000Middle;

typedef struct {
    char pad_00[0x24];
    BattleCharacterRecordFlag80000Middle *middle_24;
} BattleCharacterRecordFlag80000Root;

/* Returns bit 19 of flags_08 of the current record
   (records_DC[index_E4], stride 0x18) of the task's state block. */
u32 battle_character_record_flag_80000(BattleCharacterRecordFlag80000Root *root) {
    BattleCharacterRecordFlag80000Inner *inner = root->middle_24->inner_4C;

    return (inner->records_DC[inner->index_E4].flags_08 >> 19) & 1;
}
