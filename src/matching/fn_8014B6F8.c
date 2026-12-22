typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
typedef double f64;

/* Script parameter block: `count` words follow the header; a missing word
 * reads as zero. */
typedef struct ShipTwoCannonAttackTaskStream {
    s32 count;
    u32 values[22];
} ShipTwoCannonAttackTaskStream;

typedef struct ShipTwoCannonAttackTaskStreamOwner {
    u8 pad_000[0x10];
    ShipTwoCannonAttackTaskStream *stream;
} ShipTwoCannonAttackTaskStreamOwner;

typedef struct ShipTwoCannonAttackTaskEvent {
    u8 pad_00[0x70];
    s32 fire_70;
    u8 pad_74[0x8];
    s32 launch_7c;
    u8 pad_80[0x4];
    s32 stop_84;
    u8 pad_88[0x1C];
    s32 count_a4;
    u8 pad_a8[0x18];
    s32 release_c0;
    u8 pad_c4[0xC];
} ShipTwoCannonAttackTaskEvent;

typedef struct ShipTwoCannonAttackTaskScript {
    u8 pad_00[0x10];
    void *active_10;
    u8 pad_14[0x54];
    u8 data_68[1];
} ShipTwoCannonAttackTaskScript;

typedef struct ShipTwoCannonAttackTaskLeader {
    u8 pad_000[0x8];
    s32 side_008;
    u8 pad_00c[0x1C8];
    u8 callback_1d4[0x40];
    u8 script_214[0x8];
    ShipTwoCannonAttackTaskScript *script_21c;
    u8 pad_220[0x180];
    s16 fired_3a0;
    s16 launched_3a2;
    s16 joined_3a4;
    u8 pad_3a6[0xA2];
    s16 counted_448;
    s16 released_44a;
    u8 pad_44c[0xA4];
    ShipTwoCannonAttackTaskEvent events_4f0[1];
} ShipTwoCannonAttackTaskLeader;

typedef struct ShipTwoCannonAttackTaskTail {
    u8 pad_000[0xC04];
    s32 randomize_c04;
    u8 target_c08[1];
} ShipTwoCannonAttackTaskTail;

typedef struct ShipTwoCannonAttackTaskInner {
    u8 pad_000[0xe8];
    void *field_e8;
    u8 pad_0ec[0x9c];
    f32 field_188;
    f32 field_18c;
    f32 field_190;
} ShipTwoCannonAttackTaskInner;

typedef struct ShipTwoCannonAttackTaskSelfController {
    ShipTwoCannonAttackTaskInner *inner;
    s32 timer;
    s32 index;
    u8 pad_00c[4];
    s32 target;
    f32 fallback;
    s32 wrap_phase;
} ShipTwoCannonAttackTaskSelfController;

typedef struct ShipTwoCannonAttackTaskEntityData {
    u8 pad_000[0x1ef];
    s8 hit_1ef;
} ShipTwoCannonAttackTaskEntityData;

typedef struct ShipTwoCannonAttackTaskEntity {
    u8 pad_00[0x24];
    ShipTwoCannonAttackTaskEntityData *data_24;
} ShipTwoCannonAttackTaskEntity;

typedef struct ShipTwoCannonAttackTaskCannon {
    u8 pad_00[0x28];
    ShipTwoCannonAttackTaskEntity *entity_28;
    u8 pad_2c[0x4];
    void *model_30;
    u8 pad_34[0x4];
    void *model_38;
    u8 pad_3c[0x8];
    void *motion_44;
    u8 pad_48[0x14];
    void *motion_5c;
    u8 pad_60[0x10];
} ShipTwoCannonAttackTaskCannon;

typedef struct ShipTwoCannonAttackTaskWork {
    s32 active;
    ShipTwoCannonAttackTaskLeader *leader;
    s32 slot;
    ShipTwoCannonAttackTaskSelfController controller;
    ShipTwoCannonAttackTaskCannon first_28;
    ShipTwoCannonAttackTaskCannon second_98;
    void *projectile_108;
    s32 armed_10c;
} ShipTwoCannonAttackTaskWork;

typedef struct ShipTwoCannonAttackTaskData {
    u8 pad_000[0x17a];
    u16 id;
    u8 pad_17c[0x68];
    s32 group_1e4;
    u8 pad_1e8[0x54];
    ShipTwoCannonAttackTaskLeader *leader_23c;
} ShipTwoCannonAttackTaskData;

typedef struct ShipTwoCannonAttackTaskResource {
    u8 pad_000[0x24];
    ShipTwoCannonAttackTaskData *data;
} ShipTwoCannonAttackTaskResource;

typedef struct ShipTwoCannonAttackTaskContext {
    u8 pad_000[0xe8];
    void *field_e8;
    u8 pad_0ec[0x14];
    void *resource_100;
    u8 pad_104[0x76];
    u16 id_17a;
    u8 pad_17c[0x4c];
    ShipTwoCannonAttackTaskStreamOwner *stream_owner_1c8;
    u8 pad_1cc[0x1c];
    ShipTwoCannonAttackTaskResource *resource_1e8;
    u8 pad_1ec[0x50];
    ShipTwoCannonAttackTaskWork *work_23c;
} ShipTwoCannonAttackTaskContext;

typedef struct ShipTwoCannonAttackTaskSelf {
    u8 pad_000[0x19];
    u8 state;
    u8 pad_01a[0xa];
    ShipTwoCannonAttackTaskContext *context;
} ShipTwoCannonAttackTaskSelf;

__declspec(section ".sdata2") extern const f64 lbl_8034A748;
__declspec(section ".sdata2") extern const f64 lbl_8034A750;
__declspec(section ".sdata2") extern const f32 lbl_8034A758;
__declspec(section ".sdata2") extern const f32 lbl_8034A75C;
__declspec(section ".sdata2") extern const f32 lbl_8034A760;
__declspec(section ".sdata2") extern const char ship_leader_object_name[];

extern char ship_missing_resource_message[], ship_leader_mismatch_message[];

extern void texture_cache_register_list(void *resource);
extern void actor_script_state_create(ShipTwoCannonAttackTaskSelf *self);
extern void *field_index_spawned_object(u32 id);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void *memset(void *dest, int value, unsigned long size);
extern int fn_8025EF88(const char *left, const char *right);
extern int game_rand(void);
extern void ship_object_start_route_playback(ShipTwoCannonAttackTaskSelfController *self, s32 target, s32 value, s32 wrap_phase, s32 timer);
extern void ship_record_set_value_48(void *script, s32 mode, s32 value);
extern s32 ship_gun_latch_no_index_event(void *script, void *data);
extern void ship_cannon_display_init(ShipTwoCannonAttackTaskCannon *cannon);
extern void ship_effect_slot_bind(ShipTwoCannonAttackTaskCannon *cannon, u16 id, s32 side, s32 group, s32 kind, s32 first,
                        s32 second, s32 third, s32 fourth, s32 fifth, s32 sixth, s32 seventh);
extern void ship_cannon_display_reset(ShipTwoCannonAttackTaskCannon *cannon);
extern void ship_cannon_display_fire(ShipTwoCannonAttackTaskCannon *cannon, void *callback, void *target, s32 value);
extern void ship_cannon_display_pose(ShipTwoCannonAttackTaskCannon *cannon, void *callback, s32 armed);
extern void ship_display_control_release_emitter(ShipTwoCannonAttackTaskCannon *cannon);
extern void *ship_numbered_effect_spawn(void *model, void *motion, s16 slot);
extern void ship_effects_stop_all_forward(void *projectile);
extern void ship_context_build_matrix(void *destination, ShipTwoCannonAttackTaskContext *context, s32 *position_offset,
                        s32 *rotation_offset, void *callback);
extern s32 script_actor_step(ShipTwoCannonAttackTaskContext *context);
extern void ship_actor_draw_animated(ShipTwoCannonAttackTaskContext *context, void *nested);
extern void ship_actor_draw_static(ShipTwoCannonAttackTaskContext *context, void *nested);
extern void arena_free_list0_clone(void *resource);
extern void actor_script_state_free(ShipTwoCannonAttackTaskContext *context);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(ShipTwoCannonAttackTaskSelf *self);

#define STREAM_VALUE(context, index)                                        \
    ((context)->stream_owner_1c8->stream->count > (index)                   \
         ? (context)->stream_owner_1c8->stream->values[index]               \
         : 0)

void ship_two_cannon_attack_task(ShipTwoCannonAttackTaskSelf *self) {
    ShipTwoCannonAttackTaskContext *context;
    ShipTwoCannonAttackTaskResource *resource;
    ShipTwoCannonAttackTaskWork *work;
    ShipTwoCannonAttackTaskInner *inner;
    ShipTwoCannonAttackTaskCannon *front;
    ShipTwoCannonAttackTaskCannon *rear;
    u8 callback[0x40];
    s32 sound_a;
    s32 sound_b;
    s32 sound_c;
    ShipTwoCannonAttackTaskEvent *event;

    context = self->context;
    switch (self->state) {
    case 0:
    case 0xfe:
        texture_cache_register_list(context->resource_100);
        actor_script_state_create(self);
        self->state = 1;
        break;

    case 1:
        resource = field_index_spawned_object(STREAM_VALUE(context, 14));
        context->resource_1e8 = resource;
        if (resource == 0) {
            debug_print_compiled_out(ship_missing_resource_message, context->id_17a);
        }

        self->state = 2;
        work = arena_allocate_counted_flagged_list0(1, 0x110);
        context->work_23c = work;
        front = &work->first_28;
        rear = &work->second_98;
        memset(work, 0, 0x110);
        work->leader = context->resource_1e8->data->leader_23c;
        if (work->leader == 0 ||
            (work->leader != 0 && fn_8025EF88((char *)work->leader, ship_leader_object_name) != 0)) {
            debug_print_compiled_out(ship_leader_mismatch_message, context->id_17a, context->resource_1e8->data->id);
        }
        ship_record_set_value_48(work->leader->script_214, 2, 0x46);
        work->active = 1;
        memset(&work->controller, 0, 0x1c);
        work->controller.inner = (ShipTwoCannonAttackTaskInner *)context;
        work->controller.target = -1;
        work->controller.index = -1;
        work->controller.index = 0;
        ship_object_start_route_playback(&work->controller, 0, 1, 0, 10);

        sound_a = STREAM_VALUE(context, 18);
        sound_b = STREAM_VALUE(context, 19);
        sound_c = STREAM_VALUE(context, 20);
        if (sound_a == 0) {
            sound_a = 0x87F0;
        }
        if (sound_b == 0) {
            sound_b = 0x75F8;
        }
        if (sound_c == 0) {
            sound_c = 0x7724;
        }
        ship_cannon_display_init(front);
        ship_effect_slot_bind(front, context->id_17a, work->leader->side_008 ^ 1,
                    context->resource_1e8->data->group_1e4, 2,
                    STREAM_VALUE(context, 15), STREAM_VALUE(context, 16), 0, 0, 0, 0, 0);
        ship_cannon_display_init(rear);
        ship_effect_slot_bind(rear, context->id_17a, work->leader->side_008 ^ 1,
                    context->resource_1e8->data->group_1e4, 3, STREAM_VALUE(context, 17), 0,
                    sound_a, sound_b, sound_c, 0, 0);
        work->leader->joined_3a4++;
        /* fall through */
    case 2:
        work = context->work_23c;
        front = &work->first_28;
        rear = &work->second_98;
        if (((ShipTwoCannonAttackTaskTail *)work->leader)->randomize_c04 != 0) {
            work->slot = (context->id_17a & 3) * 2 +
                         (s32)(lbl_8034A748 * (lbl_8034A750 * (lbl_8034A758 * (f32)game_rand())));
            if (work->projectile_108 != 0) {
                ship_effects_stop_all_forward(work->projectile_108);
                work->projectile_108 = 0;
            }
            ship_cannon_display_reset(front);
            ship_cannon_display_reset(rear);
        }
        ship_context_build_matrix(work->leader->callback_1d4, context, 0, 0, callback);
        if (work->active != 0) {
            event = &work->leader->events_4f0[work->slot];
            if (work->leader->script_21c->active_10 != 0) {
                if (event->fire_70 != 0) {
                    work->armed_10c = 1;
                    ship_object_start_route_playback(&work->controller, 0x14, 1, 0, 10);
                    work->leader->fired_3a0++;
                }
                if (event->stop_84 != 0) {
                    ship_object_start_route_playback(&work->controller, 0x1e, 1, 0, 10);
                    work->armed_10c = 0;
                }
                if (event->launch_7c != 0) {
                    work->armed_10c = 0;
                    ship_numbered_effect_spawn(front->model_38, front->motion_44,
                                (s16)work->leader->side_008);
                    ship_cannon_display_fire(front, callback,
                                ((ShipTwoCannonAttackTaskTail *)work->leader)->target_c08, 0);
                    work->leader->launched_3a2++;
                }
                if (event->count_a4 != 0) {
                    work->leader->counted_448++;
                }
                if (event->release_c0 != 0) {
                    ship_cannon_display_fire(rear, callback,
                                ((ShipTwoCannonAttackTaskTail *)work->leader)->target_c08,
                                ship_gun_latch_no_index_event(work->leader->script_214, work->leader->script_21c->data_68));
                    work->projectile_108 = ship_numbered_effect_spawn(rear->model_30,
                                                       rear->motion_5c,
                                                       (s16)work->leader->side_008);
                    work->leader->released_44a++;
                }
            }
        }
        ship_cannon_display_pose(front, callback, work->armed_10c);
        ship_cannon_display_pose(rear, callback, 0);
        if (work->projectile_108 != 0 && rear->entity_28 != 0 &&
            rear->entity_28->data_24->hit_1ef != 0) {
            rear->entity_28->data_24->hit_1ef = 0;
            ship_effects_stop_all_forward(work->projectile_108);
            work->projectile_108 = 0;
        }
        if (script_actor_step(self->context) != 0) {
            break;
        }
        if (context->field_e8 != 0) {
            s32 wrap = work->controller.wrap_phase;
            if (wrap != 0) {
                if (work->controller.index == work->controller.target) {
                    inner = work->controller.inner;
                    inner->field_190 = lbl_8034A75C;
                } else {
                    inner = work->controller.inner;
                    inner->field_190 = work->controller.fallback;
                }
            }
            if (work->controller.wrap_phase == 0) {
                inner = work->controller.inner;
                if (inner->field_18c >= (f32)*(u32 *)((u8 *)inner->field_e8 + 4) - lbl_8034A75C) {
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
        work = context->work_23c;
        ship_display_control_release_emitter(&work->first_28);
        ship_display_control_release_emitter(&work->second_98);
        arena_free_list0_clone(work);
        actor_script_state_free(self->context);
        if (context->resource_100 != 0) {
            texture_cache_release_list(context->resource_100, 0);
        }
        route_task_release(self);
        break;
    }
}
