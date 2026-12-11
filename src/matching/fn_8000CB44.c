typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleStageLoadModelsAndBuffersEntry {
    s32 key_00;
    u32 data_04;
    u32 size_08;
    u32 pad_0C;
} BattleStageLoadModelsAndBuffersEntry;

typedef struct BattleStageLoadModelsAndBuffersTable {
    u32 pad_00;
    s16 count_04;
    u16 pad_06;
    BattleStageLoadModelsAndBuffersEntry entries_08[1];
} BattleStageLoadModelsAndBuffersTable;

typedef struct BattleStageLoadModelsAndBuffersSlot {
    u32 pad_00;
    void *resource_04;
    u8 pad_08[0xC];
} BattleStageLoadModelsAndBuffersSlot;

typedef struct BattleStageLoadModelsAndBuffersState {
    u16 sequence_00;
    u8 pad_02[0x1E];
    u32 index_20;
    u32 pad_24;
    BattleStageLoadModelsAndBuffersSlot *slots_28;
} BattleStageLoadModelsAndBuffersState;

typedef struct BattleStageLoadModelsAndBuffersStage {
    u32 pad_00;
    s16 number_04;
    u8 pad_06[0x0A];
} BattleStageLoadModelsAndBuffersStage;

extern BattleStageLoadModelsAndBuffersState battle_stage_state;
extern BattleStageLoadModelsAndBuffersStage battle_setup;

extern void battle_shared_model_load(void);
extern void battle_shared_buffers_load(void **output_0, void **output_1);
extern void *arena_allocate_tracked(u32 size);
extern void battle_stage_load_model(BattleStageLoadModelsAndBuffersEntry *entry);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void battle_resource_node_from_memory(const char *path, char *name, void *resource, u32 data);
extern void battle_stage_layout_command_buffer(int mode, void *buffer);
extern void arena_free_list0_clone(void *resource);

/* Matching-only emission-order aid: the unit's earlier functions
 * (battle_shared_state_init_for_index, battle_stage_load_model, battle_shared_buffers_load) put the leading 12 bytes and these
 * names first in the shared literal pool `lbl_802ACCB8`; the function selector
 * drops this helper's text and the unowned pool head. */
static const char padding_0[12] = { 0 };

const char *fn_8000CB44_names(s32 which)
{
    switch (which) {
    case 0:
        return padding_0;
    case 1:
        return "s%03d.sml";
    case 2:
        return "s%03d.sst";
    case 3:
        return "stsicon.mld";
    default:
        return "s%02d%02d.mld";
    }
}

void battle_stage_load_models_and_buffers(void)
{
    char name[0x40];
    void *resource_0;
    void *resource_1;
    BattleStageLoadModelsAndBuffersTable *table;
    BattleStageLoadModelsAndBuffersTable *commands;
    BattleStageLoadModelsAndBuffersEntry *entries;
    BattleStageLoadModelsAndBuffersEntry *records;
    u8 i;

    battle_shared_model_load();
    battle_stage_state.sequence_00 = (u8)battle_setup.number_04;
    battle_shared_buffers_load(&resource_0, &resource_1);
    table = resource_0;
    commands = resource_1;
    entries = table->entries_08;
    records = commands->entries_08;
    battle_stage_state.slots_28 = arena_allocate_tracked(table->count_04 * 0x2C);
    for (i = 0; i < table->count_04; i++) {
        battle_stage_state.index_20 = i;
        entries[i].data_04 += (u32)table;
        battle_stage_load_model(&entries[i]);
        if (battle_stage_state.sequence_00 < 100) {
            fn_8025CB24(name, "s%02d%02d.mld", battle_stage_state.sequence_00, i);
        } else {
            fn_8025CB24(name, "s%03d%02d.mld", battle_stage_state.sequence_00, i);
        }
        battle_resource_node_from_memory("/battle/", name, &battle_stage_state.slots_28[i].resource_04, entries[i].data_04);
        records[i].data_04 += (u32)commands;
        battle_stage_layout_command_buffer(i * 2 + 1, (void *)records[i].data_04);
    }
    arena_free_list0_clone(resource_0);
}
