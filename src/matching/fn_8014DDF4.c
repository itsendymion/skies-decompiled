typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct ShipActorFollowSlotRotatedTaskStream {
    s32 kind;
    u8 pad_004[0x38];
    u32 value_03c;
    u32 value_040;
    u32 value_044;
    u32 value_048;
} ShipActorFollowSlotRotatedTaskStream;

typedef struct ShipActorFollowSlotRotatedTaskStreamOwner {
    u8 pad_000[0x10];
    ShipActorFollowSlotRotatedTaskStream *stream;
} ShipActorFollowSlotRotatedTaskStreamOwner;

typedef struct ShipActorFollowSlotRotatedTaskData {
    u8 pad_000[0x17a];
    u16 id;
    u8 pad_17c[0xc0];
    void *object_23c;
} ShipActorFollowSlotRotatedTaskData;

typedef struct ShipActorFollowSlotRotatedTaskResource {
    u8 pad_000[0x24];
    ShipActorFollowSlotRotatedTaskData *data;
} ShipActorFollowSlotRotatedTaskResource;

typedef struct ShipActorFollowSlotRotatedTaskObject {
    u8 pad_000[0x1d4];
    u8 field_1d4[1];
} ShipActorFollowSlotRotatedTaskObject;

typedef struct ShipActorFollowSlotRotatedTaskWork {
    s32 active;
    ShipActorFollowSlotRotatedTaskObject *object;
    s32 index;
    f32 scale;
    s32 rotation[3];
    s32 pad_01c;
} ShipActorFollowSlotRotatedTaskWork;

typedef struct ShipActorFollowSlotRotatedTaskContext {
    u8 pad_000[0x100];
    void *resource_100;
    u8 pad_104[0x76];
    u16 id_17a;
    u8 pad_17c[0x4c];
    ShipActorFollowSlotRotatedTaskStreamOwner *stream_owner_1c8;
    u8 pad_1cc[0x1c];
    ShipActorFollowSlotRotatedTaskResource *resource_1e8;
    u8 pad_1ec[0x50];
    ShipActorFollowSlotRotatedTaskWork *work_23c;
} ShipActorFollowSlotRotatedTaskContext;

typedef struct ShipActorFollowSlotRotatedTaskSelf {
    u8 pad_000[0x19];
    u8 state;
    u8 pad_01a[0xa];
    ShipActorFollowSlotRotatedTaskContext *context;
} ShipActorFollowSlotRotatedTaskSelf;

__declspec(section ".sdata2") extern const f32 lbl_8034A760;
__declspec(section ".sdata2") extern const f32 lbl_8034A798;
__declspec(section ".sdata2") extern const f32 lbl_8034A79C;
__declspec(section ".sdata2") extern const f32 lbl_8034A7A0;
__declspec(section ".sdata2") extern const char ship_leader_object_name[];
extern char ship_missing_resource_message[];
extern char ship_leader_mismatch_message[];

extern void texture_cache_register_list(void *resource);
extern void actor_script_state_create(ShipActorFollowSlotRotatedTaskSelf *self);
extern void *field_index_spawned_object(u32 id);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void *memset(void *dest, int value, unsigned long size);
extern int fn_8025EF88(const char *left, const char *right);
extern void ship_context_build_matrix(void *destination, ShipActorFollowSlotRotatedTaskContext *context,
                        s32 *position_offset, s32 *rotation_offset,
                        void *callback);
extern s32 script_actor_step(ShipActorFollowSlotRotatedTaskContext *context);
extern void ship_actor_draw_static(ShipActorFollowSlotRotatedTaskContext *context, void *nested);
extern void arena_free_list0_clone(void *resource);
extern void actor_script_state_free(ShipActorFollowSlotRotatedTaskContext *context);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(ShipActorFollowSlotRotatedTaskSelf *self);

void ship_actor_follow_slot_rotated_task(ShipActorFollowSlotRotatedTaskSelf *self) {
    ShipActorFollowSlotRotatedTaskContext *context;
    ShipActorFollowSlotRotatedTaskStream *stream;
    ShipActorFollowSlotRotatedTaskResource *resource;
    ShipActorFollowSlotRotatedTaskWork *work;
    u32 stream_value;
    u8 callback[0x40];

    context = self->context;
    switch (self->state) {
    case 0:
    case 0xfe:
        texture_cache_register_list(context->resource_100);
        actor_script_state_create(self);
        self->state = 1;
        break;
    case 1:
        stream = context->stream_owner_1c8->stream;
        resource = field_index_spawned_object(stream->kind > 14 ? stream->value_03c : 0);
        context->resource_1e8 = resource;
        if (resource == 0) {
            debug_print_compiled_out(ship_missing_resource_message, context->id_17a);
        }
        self->state = 2;
        work = arena_allocate_counted_flagged_list0(1, 0x1c);
        context->work_23c = work;
        memset(work, 0, 0x1c);
        work->object = context->resource_1e8->data->object_23c;
        if (work->object == 0 ||
            (work->object != 0 &&
             fn_8025EF88((char *)work->object, ship_leader_object_name) != 0)) {
            debug_print_compiled_out(ship_leader_mismatch_message, context->id_17a,
                        context->resource_1e8->data->id);
        }
        stream = context->stream_owner_1c8->stream;
        if (stream->kind >= 18) {
            work->active = 1;
            stream = context->stream_owner_1c8->stream;
            work->index = stream->kind > 15 ? stream->value_040 : 0;
            stream = context->stream_owner_1c8->stream;
            stream_value = stream->kind > 17 ? stream->value_048 : 0;
            work->scale = lbl_8034A798 * (((f32)stream_value / lbl_8034A79C) / lbl_8034A7A0);
            stream = context->stream_owner_1c8->stream;
            stream_value = stream->kind > 16 ? stream->value_044 : 0;
            if (stream_value != 0) {
                work->scale = -work->scale;
            }
        }
        /* fall through */
    case 2:
        work = context->work_23c;
        if (work->active != 0) {
            if (work->scale >= lbl_8034A760) {
                work->rotation[2] += 0x3000;
            } else {
                work->rotation[2] -= 0x3000;
            }
        }
        ship_context_build_matrix(work->object->field_1d4, context, 0, work->rotation, callback);
        if (script_actor_step(self->context) == 0) {
            ship_actor_draw_static(context, callback);
        }
        break;
    case 0xff:
        arena_free_list0_clone(context->work_23c);
        actor_script_state_free(self->context);
        if (context->resource_100 != 0) {
            texture_cache_release_list(context->resource_100, 0);
        }
        route_task_release(self);
        break;
    }
}
