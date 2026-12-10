typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef struct Resource
{
    u8 unknown_00[0x10];
    u32 flags;
    u8 unknown_14[4];
    s16 duration;
    u8 unknown_1A[2];
    u8 color[4];
    u8 vector[12];
    u8 transform[0x24];
    float scale;
    s16 delay;
} Resource;
typedef struct Data
{
    u8 unknown_00[0x68];
    float value;
    u8 unknown_6C[0xEC];
    void *resource;
    u8 unknown_15C[0x98];
    void *alternate;
} Data;
typedef struct Source
{
    u8 unknown_00[0x2C];
    void *records;
} Source;
typedef struct Object
{
    u8 unknown_00[8];
    void *resource;
    u8 unknown_0C[4];
    Source *source;
    s16 count;
    u8 unknown_16[6];
    u8 vector[12];
    u8 unknown_28[0x24];
    Data *data;
} Object;
typedef struct Context
{
    u8 unknown_00[0x24];
    Object *object;
} Context;
typedef struct Payload
{
    s16 frame;
    u8 unknown_02[2];
    Context *context;
    float value;
    float scale;
    s16 start;
    s16 end;
    u8 unknown_14[0x4C];
    Resource *resource;
} Payload;
typedef struct Task
{
    u8 unknown_00[0x18];
    u8 flags;
    u8 state;
    u8 unknown_1A[0xA];
    Payload *payload;
} Task;
typedef struct Globals
{
    u8 unknown_00[0x1C4];
    int count;
} Globals;
extern Globals battle_state;
extern const float lbl_80348698, lbl_803486A4;
extern void ninja_records_apply_selection_bitset(u8 *, u8 *, s16, u32 *selection, s16 limit);
extern int fade_value_step_toward_minus_one(float *, s16);
extern void battle_character_draw_with_effect_colour(Context *, void *, void *, void *, void *, void *, int, float,
                        float, float);
extern void battle_command_task_abort_check(Resource *, u8 *);
void battle_character_colour_flash_task(Task *task)
{
    Object *object;
    Payload *payload;
    Data *data;
    int mode = 0;
    payload = task->payload;
    object = payload->context->object;
    data = object->data;
    switch (task->state)
    {
    case 0:
        if (payload->frame < payload->start)
            break;
        payload->value =
            lbl_80348698 + (float)payload->resource->color[0] / lbl_803486A4;
        if ((payload->resource->flags & 0x10000000) && payload->resource->delay != 0)
            task->state = 1;
        else
            task->state = 2;
        if (payload->resource->flags & 0x80000000)
            payload->scale = data->value;
        ninja_records_apply_selection_bitset(object->source->records, data->resource, object->count,
                    (u32 *)payload->resource->transform, 0x100);
    case 1:
        if (payload->frame < payload->start + payload->resource->delay)
            break;
        task->state = 2;
    case 2:
    {
        s16 end = payload->end;
        void *resource;
        if (payload->resource->flags & 0x10000000)
            end += payload->resource->delay;
        if (payload->frame > end + payload->resource->duration)
            task->state = 0xFA;
        if (payload->frame >= end &&
            fade_value_step_toward_minus_one(&payload->value, payload->resource->duration) == 0)
            task->state = 0xFA;
        if (!(payload->resource->flags & 0x80000000))
            payload->scale = data->value;
        if (data->alternate && (payload->resource->flags & 0x40000000))
            resource = data->alternate;
        else
            resource = object->resource;
        if (payload->resource->flags & 0x20000000)
            mode = 1;
        battle_character_draw_with_effect_colour(payload->context, resource, 0, payload->resource->vector,
                    payload->resource->color, object->vector, mode, payload->scale,
                    payload->value, payload->resource->scale);
    }
    break;
    case 0xF9:
    case 0xFA:
        task->flags |= 0x40;
        --battle_state.count;
        return;
    }
    ++payload->frame;
    battle_command_task_abort_check(payload->resource, &task->state);
}
