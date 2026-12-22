typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ShipActorFollowLeaderSwingTaskStream {
    s32 kind;
    u8 pad_004[0x38];
    u32 value_03c;
    u32 params_040[5];
} ShipActorFollowLeaderSwingTaskStream;

typedef struct ShipActorFollowLeaderSwingTaskStreamOwner {
    u8 pad_000[0x10];
    ShipActorFollowLeaderSwingTaskStream *stream;
    u8 pad_014[0x3c];
    f32 field_050;
    f32 field_054;
} ShipActorFollowLeaderSwingTaskStreamOwner;

typedef struct ShipActorFollowLeaderSwingTaskResourceData {
    u8 pad_000[0x17a];
    u16 id;
    u8 pad_17c[0xc0];
    void *object_23c;
} ShipActorFollowLeaderSwingTaskResourceData;

typedef struct ShipActorFollowLeaderSwingTaskResource {
    u8 pad_000[0x24];
    ShipActorFollowLeaderSwingTaskResourceData *data;
} ShipActorFollowLeaderSwingTaskResource;

typedef struct ShipActorFollowLeaderSwingTaskWork {
    s32 active;
    void *object_004;
    u8 name_008[0x0c];
    s32 value_014;
    s32 value_018;
    s32 value_01c;
    s32 value_020;
    s32 value_024;
    s32 value_028;
    s32 value_02c;
    s32 value_030;
} ShipActorFollowLeaderSwingTaskWork;

typedef struct ShipActorFollowLeaderSwingTaskContext {
    u8 pad_000[0xe4];
    void *object_e4;
    u8 pad_0e8[0x18];
    void *resource_100;
    u8 pad_104[0x76];
    u16 id_17a;
    u8 pad_17c[0x4c];
    ShipActorFollowLeaderSwingTaskStreamOwner *stream_owner_1c8;
    u8 pad_1cc[0x1c];
    ShipActorFollowLeaderSwingTaskResource *resource_1e8;
    u8 pad_1ec[0x50];
    ShipActorFollowLeaderSwingTaskWork *work_23c;
} ShipActorFollowLeaderSwingTaskContext;

typedef struct ShipActorFollowLeaderSwingTaskSelf {
    u8 pad_000[0x19];
    u8 state_19;
    u8 pad_01a[0xa];
    ShipActorFollowLeaderSwingTaskContext *context_24;
} ShipActorFollowLeaderSwingTaskSelf;

typedef struct ShipActorFollowLeaderSwingTaskObject {
    u8 pad_000[0x6c];
    f32 field_06c;
    s32 field_070;
    s32 field_074;
} ShipActorFollowLeaderSwingTaskObject;

extern char ship_missing_resource_message[];
extern char ship_leader_mismatch_message[];
extern u8 ship_swing_name_pairs[];
__declspec(section ".sdata2") extern const char ship_leader_object_name[];
extern const f32 lbl_8034A778;
extern const f32 lbl_8034A77C;

extern void texture_cache_register_list(void *resource);
extern void actor_script_state_create(ShipActorFollowLeaderSwingTaskSelf *self);
extern void *field_index_spawned_object(u32 id);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void *memset(void *dest, int value, unsigned long size);
extern int fn_8025EF88(const char *left, const char *right);
extern f32 angle_sine_16bit(s32 value);
extern void texcoord_clear_tree_flags(void *object);
extern void texcoord_translate_tree(void *object, s32 first, s32 second, s32 mode);
extern void ship_context_build_matrix(void *destination, ShipActorFollowLeaderSwingTaskContext *context,
                        void *position_offset, void *rotation_offset,
                        void *callback);
extern s32 script_actor_step(ShipActorFollowLeaderSwingTaskContext *context);
extern void ship_actor_draw_static(ShipActorFollowLeaderSwingTaskContext *context, void *nested);
extern void arena_free_list0_clone(void *resource);
extern void actor_script_state_free(ShipActorFollowLeaderSwingTaskContext *context);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(ShipActorFollowLeaderSwingTaskSelf *self);

void ship_actor_follow_leader_swing_task(ShipActorFollowLeaderSwingTaskSelf *self) {
    ShipActorFollowLeaderSwingTaskContext *context;
    ShipActorFollowLeaderSwingTaskResource *resource;
    ShipActorFollowLeaderSwingTaskWork *work;
    u8 callback[0x40];
    s32 i;
    s32 count;
    u8 *name;
    s32 delta_y;
    s32 delta_z;
    s32 delta_x;

    context = self->context_24;
    switch (self->state_19) {
    case 0:
    case 0xfe:
        texture_cache_register_list(context->resource_100);
        actor_script_state_create(self);
        self->state_19 = 1;
        return;

    case 1:
        resource = field_index_spawned_object(context->stream_owner_1c8->stream->kind > 14
                                   ? context->stream_owner_1c8->stream->value_03c
                                   : 0);
        context->resource_1e8 = resource;
        if (resource == 0) {
            debug_print_compiled_out(ship_missing_resource_message, context->id_17a);
        }

        self->state_19 = 2;
        work = arena_allocate_counted_flagged_list0(1, 0x3c);
        context->work_23c = work;
        memset(work, 0, 0x3c);
        work->object_004 = context->resource_1e8->data->object_23c;
        if (work->object_004 == 0 ||
            (work->object_004 != 0 && fn_8025EF88(work->object_004, ship_leader_object_name) != 0)) {
            debug_print_compiled_out(ship_leader_mismatch_message, context->id_17a, context->resource_1e8->data->id);
        }

        if (context->stream_owner_1c8->stream->kind >= 20) {
            work->active = 1;
            name = work->name_008;
            i = 0;

            count = 5;
            while (count-- != 0) {
                u32 value = context->stream_owner_1c8->stream->kind > i + 15
                                ? *(u32 *)((u8 *)context->stream_owner_1c8->stream->params_040 + i * 4)
                                : 0;
                const u8 *pair = &ship_swing_name_pairs[value * 2];

                i++;
                *name++ = *pair++;
                *name++ = *pair;
            }

            work->value_024 = ((ShipActorFollowLeaderSwingTaskObject *)work->object_004)->field_070;
            work->value_028 = ((ShipActorFollowLeaderSwingTaskObject *)work->object_004)->field_074;
            work->value_014 = 0;
            work->value_018 = 0;
            work->value_01c = 0;
            work->value_020 = 0;
            texcoord_clear_tree_flags(context->object_e4);
            work->value_02c = (s32)(lbl_8034A778 * context->stream_owner_1c8->field_050);
            work->value_030 = (s32)(lbl_8034A778 * context->stream_owner_1c8->field_054);
        }
        /* fall through */
    case 2:
        work = context->work_23c;
        if (work->active != 0) {
            work->value_014 = (s32)(((ShipActorFollowLeaderSwingTaskObject *)work->object_004)->field_06c *
                (lbl_8034A77C * angle_sine_16bit(work->value_030)) + work->value_014);
            delta_y = (work->value_014 >> 9) - (work->value_01c >> 9);
            delta_z = (((ShipActorFollowLeaderSwingTaskObject *)work->object_004)->field_070 >> 4) -
                       (work->value_024 >> 4);
            delta_x = (((ShipActorFollowLeaderSwingTaskObject *)work->object_004)->field_074 >> 4) -
                       (work->value_028 >> 4);
            if (delta_y != 0) {
                work->value_01c += delta_y * 512;
            }
            if (delta_x != 0) {
                work->value_028 += delta_x * 16;
            }
            if (delta_z != 0) {
                work->value_024 += delta_z * 16;
            }
            delta_z += delta_y;
            texcoord_translate_tree(context->object_e4, (s16)delta_z, (s16)-delta_x, 2);
        }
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
