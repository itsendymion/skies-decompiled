typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8007E13CRecord {
    void *entry_00;
    u32 payload_04[3];
    void *field_10;
    u32 payload_14[14];
} Fn8007E13CRecord;

typedef struct Fn8007E13CDescriptor {
    u32 type_00;
    u32 flags_04;
    u32 *values_08;
} Fn8007E13CDescriptor;

typedef struct Fn8007E13CEntry {
    Fn8007E13CRecord *records_00;
    Fn8007E13CDescriptor *descriptor_04;
    u32 state_08;
    u8 count_0C;
    u8 state_0D[7];
} Fn8007E13CEntry;

typedef struct Fn8007E13CGlobal {
    u32 state_00[8];
    u32 index_20;
    u32 state_24;
    Fn8007E13CEntry *table_28;
} Fn8007E13CGlobal;

typedef struct Fn8007E13CInput {
    u32 header_00[3];
    Fn8007E13CRecord *records_0C;
} Fn8007E13CInput;

extern Fn8007E13CGlobal battle_stage_state;
extern void *arena_allocate_tracked(u32 size);
extern void battle_stage_object_create_for_record(u8 index, Fn8007E13CRecord *records,
                        Fn8007E13CDescriptor *descriptor);

void battle_stage_load_entry_records(Fn8007E13CInput *arg0) {
    int i;
    Fn8007E13CRecord *records;
    Fn8007E13CDescriptor *descriptor;

    battle_stage_state.table_28[battle_stage_state.index_20].count_0C =
        battle_stage_state.table_28[battle_stage_state.index_20].descriptor_04->values_08[0];
    battle_stage_state.table_28[battle_stage_state.index_20].records_00 =
        arena_allocate_tracked(battle_stage_state.table_28[battle_stage_state.index_20].count_0C * 0x4C);
    arg0 = (Fn8007E13CInput *)arg0->records_0C;

    for (i = 0; i < battle_stage_state.table_28[battle_stage_state.index_20].count_0C; i++) {
        battle_stage_state.table_28[battle_stage_state.index_20].records_00[i] =
            ((Fn8007E13CRecord *)arg0)[i];
        descriptor = battle_stage_state.table_28[battle_stage_state.index_20].descriptor_04;
        records = battle_stage_state.table_28[battle_stage_state.index_20].records_00;
        records[i].field_10 = descriptor;
        battle_stage_object_create_for_record((u8)i, records, descriptor);
    }
}
