typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleStageLoadEntryRecordsRecord {
    void *entry_00;
    u32 payload_04[3];
    void *field_10;
    u32 payload_14[14];
} BattleStageLoadEntryRecordsRecord;

typedef struct BattleStageLoadEntryRecordsDescriptor {
    u32 type_00;
    u32 flags_04;
    u32 *values_08;
} BattleStageLoadEntryRecordsDescriptor;

typedef struct BattleStageLoadEntryRecordsEntry {
    BattleStageLoadEntryRecordsRecord *records_00;
    BattleStageLoadEntryRecordsDescriptor *descriptor_04;
    u32 state_08;
    u8 count_0C;
    u8 state_0D[7];
} BattleStageLoadEntryRecordsEntry;

typedef struct BattleStageLoadEntryRecordsGlobal {
    u32 state_00[8];
    u32 index_20;
    u32 state_24;
    BattleStageLoadEntryRecordsEntry *table_28;
} BattleStageLoadEntryRecordsGlobal;

typedef struct BattleStageLoadEntryRecordsInput {
    u32 header_00[3];
    BattleStageLoadEntryRecordsRecord *records_0C;
} BattleStageLoadEntryRecordsInput;

extern BattleStageLoadEntryRecordsGlobal battle_stage_state;
extern void *arena_allocate_tracked(u32 size);
extern void battle_stage_object_create_for_record(u8 index, BattleStageLoadEntryRecordsRecord *records,
                        BattleStageLoadEntryRecordsDescriptor *descriptor);

void battle_stage_load_entry_records(BattleStageLoadEntryRecordsInput *arg0) {
    int i;
    BattleStageLoadEntryRecordsRecord *records;
    BattleStageLoadEntryRecordsDescriptor *descriptor;

    battle_stage_state.table_28[battle_stage_state.index_20].count_0C =
        battle_stage_state.table_28[battle_stage_state.index_20].descriptor_04->values_08[0];
    battle_stage_state.table_28[battle_stage_state.index_20].records_00 =
        arena_allocate_tracked(battle_stage_state.table_28[battle_stage_state.index_20].count_0C * 0x4C);
    arg0 = (BattleStageLoadEntryRecordsInput *)arg0->records_0C;

    for (i = 0; i < battle_stage_state.table_28[battle_stage_state.index_20].count_0C; i++) {
        battle_stage_state.table_28[battle_stage_state.index_20].records_00[i] =
            ((BattleStageLoadEntryRecordsRecord *)arg0)[i];
        descriptor = battle_stage_state.table_28[battle_stage_state.index_20].descriptor_04;
        records = battle_stage_state.table_28[battle_stage_state.index_20].records_00;
        records[i].field_10 = descriptor;
        battle_stage_object_create_for_record((u8)i, records, descriptor);
    }
}
