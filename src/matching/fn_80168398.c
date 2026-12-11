typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct PositionalSfxStartTask PositionalSfxStartTask;
typedef struct PositionalSfxStartPayload PositionalSfxStartPayload;

struct PositionalSfxStartTask {
    void *callback_00;
    PositionalSfxStartTask *next_04;
    PositionalSfxStartTask *parent_08;
    void *field_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 field_19;
    u8 field_1a;
    u8 child_count_1b;
    u8 field_1c;
    u8 field_1d;
    u8 field_1e;
    u8 field_1f;
    f32 value_20;
    PositionalSfxStartPayload *payload_24;
};

struct PositionalSfxStartPayload {
    u32 field_00;
    u32 field_04;
    s32 value_08;
    u8 value_0c;
    u8 value_0d;
    s8 value_0e;
    s8 value_0f;
    u16 value_10;
    u16 field_12;
    u32 field_14;
    u32 packed_18;
    f32 value_1c;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    PositionalSfxStartTask *field_2c;
    PositionalSfxStartTask *previous_30;
    PositionalSfxStartTask *next_34;
};

extern PositionalSfxStartTask *task_layer1;
extern PositionalSfxStartTask *sound_emitter_list;
extern void positional_sfx_task_run(PositionalSfxStartTask *task);
extern PositionalSfxStartTask *task_create_after_parent(PositionalSfxStartTask *parent,
                                   void (*callback)(PositionalSfxStartTask *));
extern PositionalSfxStartPayload *arena_allocate_counted_flagged_list0(s32 count, s32 size);

void positional_sfx_start(s32 value_08, u8 value_0c, u8 value_0d, u8 value_18,
                 u16 packed_high, u8 packed_middle, f32 value_1c,
                 f32 value_20, f32 value_24, f32 value_28)
{
    PositionalSfxStartTask *task = task_create_after_parent(task_layer1, positional_sfx_task_run);

    task->payload_24 = arena_allocate_counted_flagged_list0(1, 0x4c);
    task->payload_24->field_00 = 0;
    task->payload_24->value_08 = value_08;
    task->payload_24->value_0c = value_0c;
    task->payload_24->value_0d = value_0d;
    task->payload_24->value_0e = -1;
    task->payload_24->value_10 = 0;
    task->payload_24->packed_18 = value_18;
    task->payload_24->packed_18 |= packed_middle << 8;
    task->payload_24->packed_18 |= packed_high << 16;
    task->payload_24->value_1c = value_1c;
    task->payload_24->value_20 = value_20;
    task->payload_24->value_24 = value_24;
    task->payload_24->value_28 = value_28;
    task->payload_24->value_0f = -0x7f;
    task->payload_24->field_2c = 0;
    task->payload_24->previous_30 = 0;
    task->payload_24->next_34 = sound_emitter_list;
    if (sound_emitter_list != 0) {
        sound_emitter_list->payload_24->previous_30 = task;
    }
    sound_emitter_list = task;
}
