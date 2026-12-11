typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BattleTrailTaskSpawnFromPayloadVec3;

typedef struct {
    u32 words_00[4];
} BattleTrailTaskSpawnFromPayloadHeader;

typedef struct {
    BattleTrailTaskSpawnFromPayloadHeader header_00;
    u8 pad_10[0x04];
    BattleTrailTaskSpawnFromPayloadVec3 position_14;
    u8 pad_20[0x10];
} BattleTrailTaskSpawnFromPayloadBlock;

typedef struct BattleTrailTaskSpawnFromPayloadSource {
    BattleTrailTaskSpawnFromPayloadHeader header_00;
    u8 pad_10[0x46];
    s16 value_56;
} BattleTrailTaskSpawnFromPayloadSource;

typedef struct BattleTrailTaskSpawnFromPayloadRecord {
    u8 pad_00[0x04];
    u32 value_04;
    void *data_08;
    u8 pad_0C[0x10];
    BattleTrailTaskSpawnFromPayloadSource *source_1C;
} BattleTrailTaskSpawnFromPayloadRecord;

typedef struct BattleTrailTaskSpawnFromPayloadState {
    u8 pad_00[0x02];
    s16 current_02;
    s16 limit_04;
    u8 pad_06[0x06];
    u32 value_0C;
    void *data_10;
    u32 handle_14;
    BattleTrailTaskSpawnFromPayloadBlock block_18;
} BattleTrailTaskSpawnFromPayloadState;

typedef struct BattleTrailTaskSpawnFromPayloadCommon {
    u8 pad_00[0x10];
    u8 *owner_10;
    u8 pad_14[0x08];
    BattleTrailTaskSpawnFromPayloadVec3 position_1C;
    u8 pad_28[0x24];
} BattleTrailTaskSpawnFromPayloadCommon;

typedef struct BattleTrailTaskSpawnFromPayloadPayload {
    BattleTrailTaskSpawnFromPayloadCommon common_00;
    void *record_4C;
    void *resource_50;
    s32 marker_54;
} BattleTrailTaskSpawnFromPayloadPayload;

typedef struct BattleTrailTaskSpawnFromPayloadTask {
    u8 pad_00[0x24];
    BattleTrailTaskSpawnFromPayloadPayload *payload_24;
} BattleTrailTaskSpawnFromPayloadTask;

extern void battle_trail_copy_task(BattleTrailTaskSpawnFromPayloadTask *task);
extern BattleTrailTaskSpawnFromPayloadTask *battle_task_node_create_counted(void (*callback)(BattleTrailTaskSpawnFromPayloadTask *));
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);
extern void battle_vector_copy(const BattleTrailTaskSpawnFromPayloadVec3 *source, BattleTrailTaskSpawnFromPayloadVec3 *destination);
extern void *arena_allocate_tracked(s32 size);
extern void *memset(void *destination, s32 value, u32 size);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void battle_parse_save_command_name(void *source, u32 *result);

void battle_trail_task_spawn_from_payload(BattleTrailTaskSpawnFromPayloadTask *task)
{
    BattleTrailTaskSpawnFromPayloadState *state;
    BattleTrailTaskSpawnFromPayloadTask *child;
    BattleTrailTaskSpawnFromPayloadPayload *spawned;
    BattleTrailTaskSpawnFromPayloadRecord *record;
    u32 value;
    void *data;
    BattleTrailTaskSpawnFromPayloadPayload *payload;
    s16 limit;
    BattleTrailTaskSpawnFromPayloadSource *source;
    BattleTrailTaskSpawnFromPayloadBlock block;
    u32 handle;

    payload = task->payload_24;
    record = (BattleTrailTaskSpawnFromPayloadRecord *)payload->record_4C;
    memset(&block, 0, sizeof(BattleTrailTaskSpawnFromPayloadBlock));
    battle_vector_copy(&payload->common_00.position_1C, &block.position_14);
    source = record->source_1C;
    block.header_00 = source->header_00;
    data = record->data_08;
    limit = source->value_56;
    value = record->value_04;
    child = battle_task_node_create_counted(battle_trail_copy_task);
    arena_allocate_filled(&child->payload_24, sizeof(BattleTrailTaskSpawnFromPayloadPayload), 0);
    spawned = child->payload_24;
    spawned->common_00 = task->payload_24->common_00;
    arena_allocate_filled(&spawned->record_4C, sizeof(BattleTrailTaskSpawnFromPayloadState), 0);
    state = (BattleTrailTaskSpawnFromPayloadState *)spawned->record_4C;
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
