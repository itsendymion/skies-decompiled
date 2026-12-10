typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn80048E58Vec3;

typedef struct {
    u32 words_00[5];
} Fn80048E58Header;

typedef struct {
    Fn80048E58Header header_00;
    Fn80048E58Vec3 position_14;
    f32 scale_20;
    u8 pad_24[0x0C];
} Fn80048E58Block;

typedef struct Fn80048E58Record {
    u8 pad_00[0x04];
    u32 value_04;
    void *data_08;
    void *data_0C;
    f32 scale_10;
    u8 pad_14[0x08];
    Fn80048E58Header header_1C;
    u8 pad_30[0x0C];
    Fn80048E58Vec3 position_3C;
    u8 pad_48[0x62];
    s16 limit_AA;
} Fn80048E58Record;

typedef struct Fn80048E58State {
    u8 pad_00[0x02];
    s16 current_02;
    s16 limit_04;
    u8 pad_06[0x06];
    u32 value_0C;
    void *data_10;
    u32 handle_14;
    Fn80048E58Block block_18;
} Fn80048E58State;

typedef struct Fn80048E58Common {
    u8 pad_00[0x10];
    u8 *owner_10;
    u8 pad_14[0x38];
} Fn80048E58Common;

typedef struct Fn80048E58Payload {
    Fn80048E58Common common_00;
    void *record_4C;
    void *resource_50;
    s32 marker_54;
} Fn80048E58Payload;

typedef struct Fn80048E58Task {
    u8 pad_00[0x24];
    Fn80048E58Payload *payload_24;
} Fn80048E58Task;

extern void battle_trail_copy_task(Fn80048E58Task *task);
extern Fn80048E58Task *battle_task_node_create_counted(void (*callback)(Fn80048E58Task *));
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);
extern void battle_vector_copy(const Fn80048E58Vec3 *source, Fn80048E58Vec3 *destination);
extern void *arena_allocate_tracked(s32 size);
extern void *memset(void *destination, s32 value, u32 size);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void battle_parse_save_command_name(void *source, u32 *result);

static inline void fn_80048E58_spawn(Fn80048E58Task *task, Fn80048E58Block *block, u32 value, void *data, s16 limit)
{
    Fn80048E58Task *child;
    Fn80048E58Payload *spawned;
    Fn80048E58State *state;
    u32 handle;

    child = battle_task_node_create_counted(battle_trail_copy_task);
    arena_allocate_filled(&child->payload_24, sizeof(Fn80048E58Payload), 0);
    spawned = child->payload_24;
    spawned->common_00 = task->payload_24->common_00;
    arena_allocate_filled(&spawned->record_4C, sizeof(Fn80048E58State), 0);
    state = (Fn80048E58State *)spawned->record_4C;
    state->block_18 = *block;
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

void battle_trail_task_spawn_from_record(Fn80048E58Task *task)
{
    Fn80048E58Record *record;
    void *data;
    Fn80048E58Block block;

    memset(&block, 0, sizeof(Fn80048E58Block));
    record = (Fn80048E58Record *)task->payload_24->record_4C;
    block.header_00 = record->header_1C;
    battle_vector_copy(&record->position_3C, &block.position_14);
    block.scale_20 = record->scale_10;
    data = record->data_0C;
    if (data != 0) {
        block.position_14.x = 0.0f;
        block.position_14.y = 0.0f;
        block.position_14.z = 0.0f;
        fn_80048E58_spawn(task, &block, record->value_04, record->data_0C, record->limit_AA);
    } else {
        fn_80048E58_spawn(task, &block, record->value_04, record->data_08, record->limit_AA);
    }
}
