typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BattleTrailTaskSpawnFromRecordFieldsVec3;

typedef struct {
    u32 words_00[5];
} BattleTrailTaskSpawnFromRecordFieldsHeader;

typedef struct {
    BattleTrailTaskSpawnFromRecordFieldsHeader header_00;
    BattleTrailTaskSpawnFromRecordFieldsVec3 position_14;
    f32 scale_20;
    s16 count_24;
    u8 pad_26[0x02];
    f32 rate_28;
    s16 kind_2C;
    u8 pad_2E[0x02];
} BattleTrailTaskSpawnFromRecordFieldsBlock;

typedef struct BattleTrailTaskSpawnFromRecordFieldsRecord {
    u8 pad_00[0x04];
    u32 value_04;
    void *data_08;
    f32 scale_0C;
    s16 count_10;
    u8 pad_12[0x02];
    f32 rate_14;
    u8 pad_18[0x04];
    BattleTrailTaskSpawnFromRecordFieldsHeader header_1C;
    u8 pad_30[0x10];
    BattleTrailTaskSpawnFromRecordFieldsVec3 position_40;
    u8 pad_4C[0x150];
    s16 kind_19C;
    u8 pad_19E[0x1C];
    s16 limit_1BA;
} BattleTrailTaskSpawnFromRecordFieldsRecord;

typedef struct BattleTrailTaskSpawnFromRecordFieldsState {
    u8 pad_00[0x02];
    s16 current_02;
    s16 limit_04;
    u8 pad_06[0x06];
    u32 value_0C;
    void *data_10;
    u32 handle_14;
    BattleTrailTaskSpawnFromRecordFieldsBlock block_18;
} BattleTrailTaskSpawnFromRecordFieldsState;

typedef struct BattleTrailTaskSpawnFromRecordFieldsCommon {
    u8 pad_00[0x10];
    u8 *owner_10;
    u8 pad_14[0x38];
} BattleTrailTaskSpawnFromRecordFieldsCommon;

typedef struct BattleTrailTaskSpawnFromRecordFieldsPayload {
    BattleTrailTaskSpawnFromRecordFieldsCommon common_00;
    void *record_4C;
    void *resource_50;
    s32 marker_54;
} BattleTrailTaskSpawnFromRecordFieldsPayload;

typedef struct BattleTrailTaskSpawnFromRecordFieldsTask {
    u8 pad_00[0x24];
    BattleTrailTaskSpawnFromRecordFieldsPayload *payload_24;
} BattleTrailTaskSpawnFromRecordFieldsTask;

extern void battle_trail_copy_task(BattleTrailTaskSpawnFromRecordFieldsTask *task);
extern BattleTrailTaskSpawnFromRecordFieldsTask *battle_task_node_create_counted(void (*callback)(BattleTrailTaskSpawnFromRecordFieldsTask *));
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);
extern void battle_vector_copy(const BattleTrailTaskSpawnFromRecordFieldsVec3 *source, BattleTrailTaskSpawnFromRecordFieldsVec3 *destination);
extern void *arena_allocate_tracked(s32 size);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void battle_parse_save_command_name(void *source, u32 *result);

void battle_trail_task_spawn_from_record_fields(BattleTrailTaskSpawnFromRecordFieldsTask *task)
{
    BattleTrailTaskSpawnFromRecordFieldsState *state;
    BattleTrailTaskSpawnFromRecordFieldsTask *child;
    BattleTrailTaskSpawnFromRecordFieldsPayload *spawned;
    BattleTrailTaskSpawnFromRecordFieldsRecord *record;
    u32 value;
    void *data;
    s16 limit;
    BattleTrailTaskSpawnFromRecordFieldsBlock block;
    u32 handle;

    record = (BattleTrailTaskSpawnFromRecordFieldsRecord *)task->payload_24->record_4C;
    block.header_00 = record->header_1C;
    battle_vector_copy(&record->position_40, &block.position_14);
    block.scale_20 = record->scale_0C;
    block.count_24 = record->count_10;
    block.rate_28 = record->rate_14;
    block.kind_2C = record->kind_19C;
    limit = record->limit_1BA;
    data = record->data_08;
    value = record->value_04;
    child = battle_task_node_create_counted(battle_trail_copy_task);
    arena_allocate_filled(&child->payload_24, sizeof(BattleTrailTaskSpawnFromRecordFieldsPayload), 0);
    spawned = child->payload_24;
    spawned->common_00 = task->payload_24->common_00;
    arena_allocate_filled(&spawned->record_4C, sizeof(BattleTrailTaskSpawnFromRecordFieldsState), 0);
    state = (BattleTrailTaskSpawnFromRecordFieldsState *)spawned->record_4C;
    state->block_18 = block;
    state->value_0C = value;
    if (data != 0) {
        state->data_10 = arena_allocate_tracked(0x40);
        memcpy(state->data_10, data, 0x40);
    }
    state->current_02 = 0;
    state->limit_04 = limit;
    battle_parse_save_command_name(spawned->common_00.owner_10 + 0xC, &handle);
    state->handle_14 = handle;
}
