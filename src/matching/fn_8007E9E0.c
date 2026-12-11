typedef signed short s16;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleStageObjectCreateForRecordEntry {
    void *object_00;
    u8 pad_04[0x04];
    u32 *source_08;
    u8 pad_0C[0x0A];
    s16 id_16;
    s16 kind_18;
    u8 pad_1A[0x26];
    u32 handle_40;
    u8 pad_44[0x08];
} BattleStageObjectCreateForRecordEntry;

typedef struct BattleStageObjectCreateForRecordPayload {
    BattleStageObjectCreateForRecordEntry entry_00;
    void *inner_4C;
} BattleStageObjectCreateForRecordPayload;

typedef struct BattleStageObjectCreateForRecordNode {
    u8 pad_00[0x24];
    BattleStageObjectCreateForRecordPayload *payload_24;
} BattleStageObjectCreateForRecordNode;

typedef struct BattleStageObjectCreateForRecordDescriptor {
    u8 pad_00[0x08];
    void *owner_08;
} BattleStageObjectCreateForRecordDescriptor;

typedef struct BattleStageObjectCreateForRecordTableEntry {
    BattleStageObjectCreateForRecordEntry *records_00;
    BattleStageObjectCreateForRecordDescriptor *descriptor_04;
    u8 pad_08[0x0C];
} BattleStageObjectCreateForRecordTableEntry;

typedef struct BattleStageObjectCreateForRecordState {
    u8 pad_00[0x20];
    u32 table_index_20;
    u8 pad_24[4];
    BattleStageObjectCreateForRecordTableEntry *table_28;
} BattleStageObjectCreateForRecordState;

extern BattleStageObjectCreateForRecordState battle_stage_state;
extern void *task_layer4;

extern void battle_model_record_first_chunk_item(void *owner, u32 **out, s32 id);
extern void *battle_task_kind_callback(s32 kind);
extern BattleStageObjectCreateForRecordNode *task_set_task(void *owner, void *callback);
extern void arena_allocate_filled(void *out, s32 size, s32 value);
struct ResourceTable;
extern s32 texture_cache_register_list(struct ResourceTable *table);
extern void chunk_edit_set_flag_4000_file(void *object);
extern void chunk_edit_write_material_file_forward(void *object, s32 arg1, s32 arg2);

void battle_stage_object_create_for_record(u8 index) {
    BattleStageObjectCreateForRecordState *state;
    BattleStageObjectCreateForRecordEntry *record;
    BattleStageObjectCreateForRecordEntry *entry;
    BattleStageObjectCreateForRecordNode *node;
    u32 *source;
    s32 kind;

    state = &battle_stage_state;
    record = &state->table_28[state->table_index_20].records_00[index];
    kind = record->kind_18;
    battle_model_record_first_chunk_item(state->table_28[state->table_index_20].descriptor_04->owner_08, &source,
                record->id_16);
    node = task_set_task(task_layer4, battle_task_kind_callback(kind));
    arena_allocate_filled(&node->payload_24, 0x58, 0);
    entry = &node->payload_24->entry_00;
    *entry = state->table_28[state->table_index_20].records_00[index];
    entry->source_08 = source + 2;
    if (*entry->source_08 != 0) {
        entry->handle_40 = texture_cache_register_list((struct ResourceTable *)entry->source_08);
    } else {
        entry->source_08 = 0;
    }
    entry->object_00 = (void *)*source;
    state->table_28[state->table_index_20].records_00[index] = *entry;
    if (kind != 0xFF) {
        arena_allocate_filled(&((BattleStageObjectCreateForRecordPayload *)entry)->inner_4C, 0x54, 0);
        chunk_edit_set_flag_4000_file(entry->object_00);
        chunk_edit_write_material_file_forward(entry->object_00, -1, 1);
    }
}
