typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShipActorFollowLeaderTaskStream {
    s32 kind;
    u8 pad_004[0x38];
    u32 value_03c;
} ShipActorFollowLeaderTaskStream;

typedef struct ShipActorFollowLeaderTaskStreamOwner {
    u8 pad_000[0x10];
    ShipActorFollowLeaderTaskStream *stream;
} ShipActorFollowLeaderTaskStreamOwner;

typedef struct ShipActorFollowLeaderTaskResourceData {
    u8 pad_000[0x17a];
    u16 id;
    u8 pad_17c[0xc0];
    void *object_23c;
} ShipActorFollowLeaderTaskResourceData;

typedef struct ShipActorFollowLeaderTaskResource {
    u8 pad_000[0x24];
    ShipActorFollowLeaderTaskResourceData *data;
} ShipActorFollowLeaderTaskResource;

typedef struct ShipActorFollowLeaderTaskWork {
    s32 active;
    void *object_004;
} ShipActorFollowLeaderTaskWork;

typedef struct ShipActorFollowLeaderTaskContext {
    u8 pad_000[0x100];
    void *resource_100;
    u8 pad_104[0x76];
    u16 id_17a;
    u8 pad_17c[0x4c];
    ShipActorFollowLeaderTaskStreamOwner *stream_owner_1c8;
    u8 pad_1cc[0x1c];
    ShipActorFollowLeaderTaskResource *resource_1e8;
    u8 pad_1ec[0x50];
    ShipActorFollowLeaderTaskWork *work_23c;
} ShipActorFollowLeaderTaskContext;

typedef struct ShipActorFollowLeaderTaskSelf {
    u8 pad_000[0x19];
    u8 state_19;
    u8 pad_01a[0xa];
    ShipActorFollowLeaderTaskContext *context_24;
} ShipActorFollowLeaderTaskSelf;

extern char ship_missing_resource_message[];
extern const f32 lbl_8034A75C;

extern void texture_cache_register_list(void *resource);
extern void actor_script_state_create(ShipActorFollowLeaderTaskSelf *self);
extern void *field_index_spawned_object(u32 id);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void *memset(void *dest, int value, unsigned long size);
extern void actor_switch_motion(s32 target, ShipActorFollowLeaderTaskContext *context, f32 phase);
extern void ship_context_build_matrix(void *destination, ShipActorFollowLeaderTaskContext *context,
                        void *position_offset, void *rotation_offset,
                        void *callback);
extern s32 script_actor_step(ShipActorFollowLeaderTaskContext *context);
extern void ship_actor_draw_static(ShipActorFollowLeaderTaskContext *context, void *nested);
extern void arena_free_list0_clone(void *resource);
extern void actor_script_state_free(ShipActorFollowLeaderTaskContext *context);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(ShipActorFollowLeaderTaskSelf *self);

void ship_actor_follow_leader_task(ShipActorFollowLeaderTaskSelf *self) {
    ShipActorFollowLeaderTaskContext *context;
    ShipActorFollowLeaderTaskStream *stream;
    ShipActorFollowLeaderTaskResource *resource;
    ShipActorFollowLeaderTaskWork *work;
    u8 callback[0x40];

    context = self->context_24;
    switch (self->state_19) {
    case 0:
    case 0xfe:
        texture_cache_register_list(context->resource_100);
        actor_script_state_create(self);
        self->state_19 = 1;
        return;

    case 1:
        stream = context->stream_owner_1c8->stream;
        resource = field_index_spawned_object(stream->kind > 14 ? stream->value_03c : 0);
        context->resource_1e8 = resource;
        if (resource == 0) {
            debug_print_compiled_out(ship_missing_resource_message, context->id_17a);
        }

        self->state_19 = 2;
        work = arena_allocate_counted_flagged_list0(1, 12);
        context->work_23c = work;
        memset(work, 0, 12);
        work->object_004 = context->resource_1e8->data->object_23c;

        if (context->stream_owner_1c8->stream->kind >= 15) {
            work->active = 1;
            actor_switch_motion(0, context, lbl_8034A75C);
        }
        /* fall through */
    case 2:
        work = context->work_23c;
        ship_context_build_matrix((u8 *)work->object_004 + 0x1d4,
                    context, 0, 0, callback);
        if (script_actor_step(self->context_24) != 0) {
            return;
        }
        ship_actor_draw_static(context, callback);
        return;

    case 0xff:
        arena_free_list0_clone(context->work_23c);
        actor_script_state_free(self->context_24);
        if (context->resource_100 != 0) {
            texture_cache_release_list(context->resource_100, 0);
        }
        route_task_release(self);
        return;

    default:
        return;
    }
}
