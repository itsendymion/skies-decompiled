typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct ShipActorFollowSlotAnimatedTaskStream {
    s32 kind;
    u8 pad_004[0x38];
    u32 value_03c;
    u32 value_040;
    u32 value_044;
    u32 value_048;
} ShipActorFollowSlotAnimatedTaskStream;

typedef struct ShipActorFollowSlotAnimatedTaskStreamOwner {
    u8 pad_000[0x10];
    ShipActorFollowSlotAnimatedTaskStream *stream;
} ShipActorFollowSlotAnimatedTaskStreamOwner;

typedef struct ShipActorFollowSlotAnimatedTaskData {
    u8 pad_000[0x17a];
    u16 id;
    u8 pad_17c[0xc0];
    void *object_23c;
} ShipActorFollowSlotAnimatedTaskData;

typedef struct ShipActorFollowSlotAnimatedTaskResource {
    u8 pad_000[0x24];
    ShipActorFollowSlotAnimatedTaskData *data;
} ShipActorFollowSlotAnimatedTaskResource;

typedef struct ShipActorFollowSlotAnimatedTaskInner {
    u8 pad_000[0xe8];
    void *field_e8;
    u8 pad_0ec[0x9c];
    f32 field_188;
    f32 field_18c;
    f32 field_190;
    u8 pad_194[0x34];
    ShipActorFollowSlotAnimatedTaskStreamOwner *stream_owner_1c8;
} ShipActorFollowSlotAnimatedTaskInner;

typedef struct ShipActorFollowSlotAnimatedTaskSelfController {
    ShipActorFollowSlotAnimatedTaskInner *inner;
    s32 timer;
    s32 index;
    u8 pad_00c[4];
    s32 target;
    f32 fallback;
    s32 wrap_phase;
} ShipActorFollowSlotAnimatedTaskSelfController;

typedef struct ShipActorFollowSlotAnimatedTaskObject {
    u8 pad_000[0x2c];
    f32 field_02c;
    u8 pad_030[0x68];
    s32 field_098[0x1b];
    s32 field_104[0x22];
    u8 pad_18c[4];
    f32 field_190;
    u8 pad_194[0x40];
    u8 field_1d4[1];
} ShipActorFollowSlotAnimatedTaskObject;

typedef struct ShipActorFollowSlotAnimatedTaskWork {
    s32 active;
    ShipActorFollowSlotAnimatedTaskObject *object;
    s32 index;
    f32 scale;
    ShipActorFollowSlotAnimatedTaskSelfController controller;
} ShipActorFollowSlotAnimatedTaskWork;

typedef struct ShipActorFollowSlotAnimatedTaskContext {
    u8 pad_000[0xe8];
    void *field_e8;
    u8 pad_0ec[0x14];
    void *resource_100;
    u8 pad_104[0x76];
    u16 id_17a;
    u8 pad_17c[0x10];
    f32 field_18c;
    f32 field_190;
    u8 pad_194[0x34];
    ShipActorFollowSlotAnimatedTaskStreamOwner *stream_owner_1c8;
    u8 pad_1cc[0x1c];
    ShipActorFollowSlotAnimatedTaskResource *resource_1e8;
    u8 pad_1ec[0x50];
    ShipActorFollowSlotAnimatedTaskWork *work_23c;
} ShipActorFollowSlotAnimatedTaskContext;

typedef struct ShipActorFollowSlotAnimatedTaskSelf {
    u8 pad_000[0x19];
    u8 state;
    u8 pad_01a[0xa];
    ShipActorFollowSlotAnimatedTaskContext *context;
} ShipActorFollowSlotAnimatedTaskSelf;

typedef struct ShipActorFollowSlotAnimatedTaskOffsets {
    u8 pad_000[0x18];
    s32 x;
    s32 y;
    s32 z;
} ShipActorFollowSlotAnimatedTaskOffsets;

__declspec(section ".sdata2") extern const f32 lbl_8034A75C;
__declspec(section ".sdata2") extern const f32 lbl_8034A760;
__declspec(section ".sdata2") extern const f64 lbl_8034A748;
__declspec(section ".sdata2") extern const f64 lbl_8034A768;
__declspec(section ".sdata2") extern const f64 lbl_8034A770;
__declspec(section ".sdata2") extern const f64 lbl_8034A788;
__declspec(section ".sdata2") extern const f64 lbl_8034A790;
__declspec(section ".sdata2") extern const f32 lbl_8034A780;
__declspec(section ".sdata2") extern const char ship_leader_object_name[];

typedef struct ShipActorFollowSlotAnimatedTaskMessages {
    u8 pad_000[0x18];
    s32 x;
    s32 y;
    s32 z;
} ShipActorFollowSlotAnimatedTaskMessages;

extern ShipActorFollowSlotAnimatedTaskMessages ship_actor_messages;

extern void texture_cache_register_list(void *resource);
extern void actor_script_state_create(ShipActorFollowSlotAnimatedTaskSelf *self);
extern void *field_index_spawned_object(u32 id);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void *memset(void *dest, int value, unsigned long size);
extern int fn_8025EF88(const char *left, const char *right);
extern void ship_object_start_route_playback(ShipActorFollowSlotAnimatedTaskSelfController *self,
                        s32 target, s32 value, s32 wrap_phase, s32 timer);
extern void ship_context_build_matrix(void *destination, ShipActorFollowSlotAnimatedTaskContext *context,
                        s32 *position_offset, s32 *rotation_offset,
                        void *callback);
extern s32 script_actor_step(ShipActorFollowSlotAnimatedTaskContext *context);
extern void ship_actor_draw_animated(ShipActorFollowSlotAnimatedTaskContext *context, void *nested);
extern void ship_actor_draw_static(ShipActorFollowSlotAnimatedTaskContext *context, void *nested);
extern void arena_free_list0_clone(void *resource);
extern void actor_script_state_free(ShipActorFollowSlotAnimatedTaskContext *context);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(ShipActorFollowSlotAnimatedTaskSelf *self);

void ship_actor_follow_slot_animated_task(ShipActorFollowSlotAnimatedTaskSelf *self) {
    ShipActorFollowSlotAnimatedTaskContext *context;
    ShipActorFollowSlotAnimatedTaskStream *stream;
    ShipActorFollowSlotAnimatedTaskResource *resource;
    ShipActorFollowSlotAnimatedTaskWork *work;
    ShipActorFollowSlotAnimatedTaskObject *object;
    ShipActorFollowSlotAnimatedTaskMessages *messages;
    u32 stream_value;
    ShipActorFollowSlotAnimatedTaskInner *inner;
    s32 rotation[3];
    u8 callback[0x40];

    context = self->context;
    messages = &ship_actor_messages;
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
            debug_print_compiled_out((char *)messages + 0x24, context->id_17a);
        }

        self->state = 2;
        work = arena_allocate_counted_flagged_list0(1, 0x2c);
        context->work_23c = work;
        memset(work, 0, 0x2c);
        work->object = context->resource_1e8->data->object_23c;
        if (work->object == 0 ||
            (work->object != 0 &&
             fn_8025EF88((char *)work->object, ship_leader_object_name) != 0)) {
            debug_print_compiled_out((char *)messages + 0x40, context->id_17a,
                        context->resource_1e8->data->id);
        }
        context->field_e8 = 0;
        stream = context->stream_owner_1c8->stream;
        if (stream->kind >= 18) {
            work->active = 1;
            stream = context->stream_owner_1c8->stream;
            work->index = stream->kind > 15 ? stream->value_040 : 0;
            stream = context->stream_owner_1c8->stream;
            stream_value = stream->kind > 17 ? stream->value_048 : 0;
            work->scale = (f32)stream_value / lbl_8034A780;
            stream = context->stream_owner_1c8->stream;
            stream_value = stream->kind > 16 ? stream->value_044 : 0;
            if (stream_value != 0) {
                work->scale = -work->scale;
            }
            memset(&work->controller, 0, 0x1c);
            work->controller.inner = (ShipActorFollowSlotAnimatedTaskInner *)context;
            work->controller.target = -1;
            work->controller.index = -1;
            work->controller.index = 0;
            ship_object_start_route_playback(&work->controller, 0, 1, 1, 10);
        }
        /* fall through */
    case 2:
        rotation[0] = messages->x;
        rotation[1] = messages->y;
        rotation[2] = messages->z;
        work = context->work_23c;
        if (work->active != 0) {
            rotation[work->index] =
                (s32)(work->scale *
                      (f32)(work->object->field_098[work->index] -
                            work->object->field_104[work->index]));
        }
        ship_context_build_matrix(work->object->field_1d4, context, 0, rotation, callback);
        if (script_actor_step(self->context) != 0) {
            break;
        }
        if (context->field_e8 != 0) {
            f64 delta;
            f32 value;
            s32 wrap;

            object = work->object;
            wrap = work->controller.wrap_phase;
            delta = object->field_02c;
            delta -= lbl_8034A748;
            value = delta * lbl_8034A790 + lbl_8034A788;
            if (wrap != 0) {
                if (work->controller.index == work->controller.target) {
                    inner = work->controller.inner;
                    inner->field_190 = value;
                } else {
                    inner = work->controller.inner;
                    inner->field_190 = work->controller.fallback;
                }
            }
            if (work->controller.wrap_phase == 0) {
                inner = work->controller.inner;
                if (inner->field_18c >=
                    (f32)*(u32 *)((u8 *)inner->field_e8 + 4) -
                        lbl_8034A75C) {
                    inner->field_190 = lbl_8034A760;
                    work->controller.timer = 0;
                }
            }
            ship_actor_draw_animated(context, callback);
        } else {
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
