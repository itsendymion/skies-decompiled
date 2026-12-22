typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

/* Script parameter block:  entries follow the header word; a missing
 * entry reads as zero. */
typedef struct Stream {
    s32 count;
    s32 values[30];
} Stream;
typedef struct StreamOwner {
    u8 unknown_000[0x10];
    Stream *stream;
    u8 unknown_014[0x40];
    f32 angle;
} StreamOwner;
typedef struct ResourceData {
    u8 unknown_000[0x17a];
    u16 id;
    u8 unknown_17c[0x68];
    void *payload;
    u8 unknown_1e8[7];
    s8 finished;
    u8 unknown_1f0[0x4c];
    void *object;
} ResourceData;
typedef struct Resource {
    u8 unknown_000[0x24];
    ResourceData *data;
} Resource;
typedef struct Context Context;
typedef struct Work Work;
typedef struct Animation {
    u32 unknown_000;
    u32 duration;
} Animation;
struct Context {
    u8 unknown_000[0xe8];
    Animation *animation;
    u8 unknown_0ec[0x14];
    void *resource;
    u8 unknown_104[0x76];
    u16 id;
    u8 unknown_17c[0x10];
    f32 position, phase;
    u8 unknown_194[0x34];
    StreamOwner *stream_owner;
    u8 unknown_1cc[0x1c];
    Resource *leader;
    u8 unknown_1ec[0x50];
    Work *work;
};
typedef struct Self {
    u8 unknown_000[0x19];
    u8 state;
    u8 unknown_01a[0x0a];
    Context *context;
} Self;
typedef struct MotionControl {
    Context *context;
    s32 timer, index, unknown_00c, target;
    f32 fallback;
    s32 wrap;
} MotionControl;
typedef struct DisplayControl {
    u8 unknown_000[0x28];
    Resource *owner;
    u32 unknown_02c;
    void *model;
    u32 unknown_034;
    void *first;
    u8 unknown_03c[8];
    void *second;
    u8 unknown_048[0x14];
    void *third;
    u8 unknown_060[0x10];
} DisplayControl;
typedef struct GunControl {
    s16 alternation, attempts, shots, displays, starts;
    u8 unknown_00a[0x9e];
} GunControl;
typedef struct ChannelEvent {
    s32 unknown_000, aim, trigger, unknown_00c, track, display, reset_step, reset;
    u8 unknown_020[0x14];
} ChannelEvent;
typedef struct Event {
    ChannelEvent channels[4];
} Event;
typedef struct Model {
    u8 unknown_000[0x30];
    s16 firing;
    u16 unknown_032;
    s32 rotation;
    GunControl guns[2];
    u8 unknown_188[0x154];
    Event events[8];
    u8 unknown_95c[0x78];
    s32 angle_first, unknown_9d8, angle_second;
    u8 unknown_9e0[0x10];
    s32 reset;
    f32 vector[3];
} Model;
typedef struct Side {
    u8 unknown_000[0x10];
    Model *model;
    u32 unknown_014;
    void *transform;
} Side;
typedef struct LeaderChannel {
    void *selector;
    s32 target;
    u8 unknown_008[0x14];
} LeaderChannel;
typedef struct LeaderData {
    u8 unknown_000[0x10];
    void *active;
    LeaderChannel channels[2];
} LeaderData;
struct Work {
    s32 active, side, alternate;
    Model *model;
    s32 event_index;
    MotionControl motion;
    s32 channel;
    s32 angle_034, angle_038, angle_03c, angle_040, upper, lower;
    s32 first_id, first_delay, second_id, second_delay;
    s32 reference, expanded_upper, expanded_lower;
    s8 aiming;
    u8 unknown_069[3];
    s32 first_timer, second_timer;
    void *interpolation;
    s32 rotation[3];
    s8 eligible, phase, pending, firing, resetting, captured;
    u8 unknown_08a[2];
    s32 targets[2];
    s8 skip;
    u8 unknown_095[3];
    DisplayControl first, second;
    void *first_handle, *second_handle;
    u32 unknown_180;
};
typedef char WorkSize[(sizeof(Work) == 0x184) ? 1 : -1];
typedef char ModelSize[(sizeof(Model) == 0xa00) ? 1 : -1];

__declspec(section ".sdata") extern Side *route_owners[2];
__declspec(section ".sdata2") extern const char ship_leader_object_name[];
extern char ship_actor_messages[];
extern void texture_cache_register_list(void *);
extern void actor_script_state_create(Self *);
extern Resource *field_index_spawned_object(u32);
extern void debug_print_compiled_out(char *, ...);
extern void ship_diagnostic_record(char *, u32, s32);
extern void *arena_allocate_counted_flagged_list0(u32, u32);
extern void *memset(void *, s32, u32);
extern s32 ship_resource_name_prefix_class(ResourceData *);
extern s32 fn_8025EF88(void *, const char *);
extern void *interp_set_create(s32);
extern void interp_set_free(void *);
extern void interp_track_setup(void *, s32, u32, f32, u32, u32, f32, f32, f32, f32);
extern void interp_set_start(void *, s32, f32);
extern void interp_set_step(void *);
extern f32 interp_track_value(void *, s32);
extern void ship_record_set_value_48(Model *, s32, s32);
extern void ship_cells_mark_angular_span(GunControl *, s32, s32, s32, s32, s32, s32, s32);
extern void ship_object_start_route_playback(MotionControl *, s32, s32, s32, s32);
extern void ship_cannon_display_init(DisplayControl *);
extern void ship_effect_slot_bind(DisplayControl *, s32, s32, void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 game_rand(void);
extern void ship_effects_stop_all_forward(void *);
extern void ship_cannon_display_reset(DisplayControl *);
extern void ship_cannon_display_set_enabled(DisplayControl *, s32);
extern void ship_context_build_matrix(void *, Context *, void *, s32 *, f32 (*)[4]);
extern void *ship_numbered_effect_spawn(void *, void *, s16);
extern void ship_cannon_display_fire(DisplayControl *, f32 (*)[4], f32 *, s32);
extern s32 ship_gun_latch_no_index_event(Model *, LeaderChannel *);
extern void ship_cannon_display_pose(DisplayControl *, f32 (*)[4], s32);
extern void ship_display_control_release_emitter(DisplayControl *);
extern s32 script_actor_step(Context *);
extern void ship_actor_draw_animated(Context *, f32 (*)[4]);
extern void ship_actor_draw_static(Context *, f32 (*)[4]);
extern void arena_free_list0_clone(void *);
extern void actor_script_state_free(Context *);
extern void texture_cache_release_list(void *, s32);
extern void route_task_release(Self *);

#define STREAM_VALUE(context, index) \
    ((context)->stream_owner->stream->count > (index) ? (context)->stream_owner->stream->values[index] : 0)

void ship_gun_turret_task(Self *self)
{
    Work *work;
    Context *context;
    char *messages;

    context = self->context;
    messages = ship_actor_messages;

    switch (self->state) {
    case 0:
    case 0xfe:
        texture_cache_register_list(context->resource);
        actor_script_state_create(self);
        self->state = 1;
        break;
    case 1: {
        Work *work;
        Resource *resource;
        DisplayControl *second, *first;
        LeaderData *leader;
        s32 id;
        s32 negative;
        s32 a;
        s32 c;
        s32 b;

        resource = field_index_spawned_object(STREAM_VALUE(context, 14));
        context->leader = resource;
        if (!resource) debug_print_compiled_out(messages + 0x24, context->id);
        leader = context->leader->data->payload;
        self->state = 2;
        work = arena_allocate_counted_flagged_list0(1, sizeof(Work));
        context->work = work;
        first = &work->first;
        second = &work->second;
        memset(work, 0, sizeof(Work));
        work->alternate = ship_resource_name_prefix_class(context->leader->data);
        if (!work->alternate) {
            if (!context->leader->data->object || (context->leader->data->object && fn_8025EF88(context->leader->data->object, ship_leader_object_name)))
                debug_print_compiled_out(messages + 0x40, context->id, context->leader->data->id);
            if (context->leader->data->id == 0) work->side = 0;
            else work->side = 1;
        } else work->side = 1;
        work->model = route_owners[work->side]->model;
        work->interpolation = interp_set_create(3);
        interp_track_setup(work->interpolation, 0, 2, 0.0f, 0, 0,
                    0.0f, 0.0f, 0.0f, 0.0f);
        work->active = 1;
        work->channel = STREAM_VALUE(context, 15);
        if (work->channel < 0 || work->channel > 1) {
            ship_diagnostic_record(messages + 0x60, context->id, work->channel);
            work->channel = 0;
        }
        work->angle_034 = (s32)((65536.0f / 360.0f) * (f32)(u32)STREAM_VALUE(context, 16));
        work->angle_038 = -(s32)((65536.0f / 360.0f) * (f32)(u32)STREAM_VALUE(context, 17));
        work->angle_03c = (s32)((65536.0f / 360.0f) * (f32)(u32)STREAM_VALUE(context, 18));
        work->angle_040 = (s32)((65536.0f / 360.0f) * (f32)(u32)STREAM_VALUE(context, 19));
        work->upper = (s32)((65536.0f / 360.0f) * (f32)(u32)STREAM_VALUE(context, 20));
        work->lower = -(s32)((65536.0f / 360.0f) * (f32)(u32)STREAM_VALUE(context, 21));
        work->first_id = STREAM_VALUE(context, 22);
        work->first_delay = STREAM_VALUE(context, 23);
        work->second_id = STREAM_VALUE(context, 24);
        work->second_delay = STREAM_VALUE(context, 25);
        {
            s32 angle = (s32)((65536.0f / 360.0f) * context->stream_owner->angle);
            s32 margin;
            angle &= 0xffff;
            if (angle >= 0x8000) angle = -(0x10000 - angle);
            work->reference = angle;
            work->expanded_upper = work->reference + work->upper + work->angle_034;
            work->expanded_lower = work->reference + work->lower + work->angle_038;
            margin = (work->expanded_upper - work->expanded_lower) / 8;
            work->expanded_upper = work->expanded_upper + margin + 0x71c;
            work->expanded_lower = work->expanded_lower - margin - 0x71c;
        }
        if (work->first_delay > 10) {
            ship_diagnostic_record(messages + 0x7c, context->id, work->first_delay);
            work->first_delay = 10;
        }
        if (work->second_delay > 10) {
            ship_diagnostic_record(messages + 0x9c, context->id, work->second_delay);
            work->second_delay = 10;
        }
        if (work->lower || work->upper) {
            work->aiming = 1;
            ship_record_set_value_48(work->model, work->channel, 0x78);
        }
        {
            a = STREAM_VALUE(context, 27);
            b = STREAM_VALUE(context, 28);
            c = STREAM_VALUE(context, 29);
            if (context->stream_owner->stream->count > 22) {
                id = context->stream_owner->stream->values[22];
            } else {
                id = 0;
            }
            negative = 0;
            if (id < -1) {
                id = -id;
                negative = 1;
                work->first_id = id;
                a = 0;
                b = 0;
                c = 0;
            }
            ship_cannon_display_init(first);
            ship_effect_slot_bind(first, context->id, work->side ^ 1, leader, work->channel,
                        id, STREAM_VALUE(context, 26), a, b, c, 0, negative);
        }
        {
            a = STREAM_VALUE(context, 27);
            b = STREAM_VALUE(context, 28);
            c = STREAM_VALUE(context, 29);
            id = STREAM_VALUE(context, 24);
            negative = 0;
            if (id < -1) {
                id = -id;
                negative = 1;
                work->second_id = id;
                a = 0;
                b = 0;
                c = 0;
            }
            if (id > 0) {
                ship_cannon_display_init(second);
                ship_effect_slot_bind(second, context->id, work->side ^ 1, leader, work->channel,
                            id, STREAM_VALUE(context, 26), a, b, c, 0, negative);
            }
        }
        memset(&work->motion, 0, sizeof(MotionControl));
        work->motion.context = context;
        work->motion.target = -1;
        work->motion.index = -1;
        work->motion.index = 0;
        ship_object_start_route_playback(&work->motion, 0, 1, 0, 10);
        {
            s32 angle = (s32)((65536.0f / 360.0f) * context->stream_owner->angle);
            angle &= 0xffff;
            if (angle >= 0x8000) angle = -(0x10000 - angle);
            ship_cells_mark_angular_span(&work->model->guns[work->channel], angle,
                        work->angle_034 * 90 / 100, work->angle_038 * 90 / 100,
                        -work->angle_03c * 90 / 100, work->angle_040 * 90 / 100,
                        work->upper * 90 / 100, work->lower * 90 / 100);
        }
        work->model->guns[work->channel].starts++;
        /* The initialised task updates in the same frame. */
    }
    case 2:
        {
            s32 fire_first = 0;
            DisplayControl *second;
            DisplayControl *first;
            Work *work;
            LeaderData *leader;
            s32 fire_second = 0;
            Event *base;
            Event *current;
            f32 matrix[4][4];
            s32 deltas[2];
            s32 observed[2];
            work = context->work;
            first = &work->first;
            second = &work->second;
            leader = context->leader->data->payload;
            if (work->model->reset) {
                work->eligible = 0;
                work->skip = 0;
                work->event_index = (context->id & 3) * 2 +
                    (s32)(2.0 * (0.99 *
                           (f64)((1.0f / 32768.0f) * (f32)game_rand())));
                if (work->first_handle) {
                    ship_effects_stop_all_forward(work->first_handle);
                    work->first_handle = 0;
                }
                if (work->second_handle) {
                    ship_effects_stop_all_forward(work->second_handle);
                    work->second_handle = 0;
                }
                work->pending = 0;
                work->phase = 0;
                work->captured = 0;
                work->eligible = 0;
                ship_cannon_display_reset(first);
                ship_cannon_display_reset(second);
                work->targets[0] = 0;
                work->targets[1] = 0;
            }
            base = &work->model->events[0];
            current = &work->model->events[work->event_index];
            if (!work->active) work->skip = 1;
            if (!work->skip) {
                if (leader->active &&
                    (base->channels[work->channel].aim || base->channels[work->channel].track)) {
                    s32 i;
                    observed[0] = work->model->angle_first;
                    observed[1] = work->model->angle_second;
                    if (observed[0] >= work->expanded_lower && observed[0] <= work->expanded_upper)
                        work->eligible = 1;
                    for (i = 0; i < 2; i++) {
                        if (i != 0 || !work->captured) {
                            work->captured = 1;
                            deltas[i] = observed[i] - work->reference;
                            if (deltas[i] < 0) {
                                if (deltas[i] < -0x8000) deltas[i] += 0x10000;
                            } else if (deltas[i] > 0x8000) deltas[i] -= 0x10000;
                            work->targets[i] = deltas[i] < work->upper ? deltas[i] : work->upper;
                            work->targets[i] = work->targets[i] > work->lower ? work->targets[i] : work->lower;
                        }
                    }
                }
                if (current->channels[work->channel].reset) {
                    interp_track_setup(work->interpolation, 0, 2, (f32)work->rotation[1], 0, 0,
                                0.0f, 0.0f, 0.0f, 0.0f);
                    interp_set_start(work->interpolation, 0x3c, 1.0f);
                    work->resetting = 1;
                }
                switch (work->phase) {
                default:
                    break;
                case 0:
                    if (base->channels[work->channel].trigger) {
                        work->firing = 0;
                        work->resetting = 0;
                        if (work->eligible) work->model->guns[work->channel].attempts++;
                        else work->skip = 1;
                        work->phase = 1;
                    }
                    break;
                case 1:
                    if (work->model->guns[work->channel].attempts >= 8) {
                        work->skip = work->model->guns[work->channel].alternation & 1;
                        work->model->guns[work->channel].alternation++;
                    }
                    work->phase = 2;
                    break;
                case 2:
                    break;
                }
                if (current->channels[work->channel].trigger) work->pending = 1;
                if (work->pending && work->phase == 2) {
                    s32 enabled = 0;
                    work->pending = 0;
                    if (!work->skip) {
                        if (leader->channels[work->channel].target != -1) enabled = 1;
                        ship_cannon_display_set_enabled(second, enabled);
                        ship_cannon_display_set_enabled(first, enabled);
                        if (work->eligible) {
                            if (work->aiming) {
                                interp_track_setup(work->interpolation, 0, 2, (f32)work->rotation[1], 0, 0,
                                            0.0f, 0.0f, (f32)work->targets[0], 0.0f);
                                interp_set_start(work->interpolation, 0x34, 1.0f);
                                work->firing = 1;
                                work->model->guns[work->channel].shots++;
                            } else {
                                work->firing = 1;
                                work->model->guns[work->channel].shots++;
                            }
                        }
                    }
                }
                if (current->channels[work->channel].display && work->firing) {
                    work->model->guns[work->channel].displays++;
                    if (work->first_id >= 0) work->first_timer = work->first_delay + 1;
                    if (work->second_id >= 0) work->second_timer = work->second_delay + 1;
                }
                if (work->first_timer > 0) {
                    work->first_timer--;
                    if (work->first_timer == 0) {
                        ship_object_start_route_playback(&work->motion, 10, 1, 0, 10);
                        if (work->first_timer == 0 && work->second_timer == 0) work->firing = 0;
                        fire_first = 1;
                        work->model->firing = 1;
                        if (work->aiming) {
                            work->model->rotation = work->rotation[1];
                        } else {
                            work->model->rotation = (s32)((65536.0f / 360.0f) * context->stream_owner->angle);
                            work->model->rotation &= 0xffff;
                            if (work->model->rotation >= 0x8000)
                                work->model->rotation = -(0x10000 - work->model->rotation);
                        }
                    }
                }
                if (work->second_timer > 0) {
                    work->second_timer--;
                    if (work->second_timer == 0) {
                        if (work->first_timer == 0 && work->second_timer == 0) work->firing = 0;
                        fire_second = 1;
                        work->model->firing = 1;
                        if (work->aiming) {
                            work->model->rotation = work->rotation[1];
                        } else {
                            work->model->rotation = (s32)((65536.0f / 360.0f) * context->stream_owner->angle);
                            work->model->rotation &= 0xffff;
                            if (work->model->rotation >= 0x8000)
                                work->model->rotation = -(0x10000 - work->model->rotation);
                        }
                    }
                }
                if (work->aiming && work->eligible) {
                    if (work->firing && current->channels[work->channel].aim) {
                        interp_set_step(work->interpolation);
                        work->rotation[1] = (s32)interp_track_value(work->interpolation, 0);
                        work->rotation[1] &= 0xffff;
                        if (work->rotation[1] >= 0x8000) work->rotation[1] = -(0x10000 - work->rotation[1]);
                    }
                    if (current->channels[work->channel].track) {
                        s32 delta = work->targets[1] - work->rotation[1];
                        s32 step;
                        if (delta >= 0) {
                            step = 200;
                            if (delta < 200) step = delta;
                        } else {
                            step = -200;
                            if (delta > -200) step = delta;
                        }
                        work->rotation[1] += step;
                        {
                            s32 angle = work->upper;
                            if (work->rotation[1] < angle) angle = work->rotation[1];
                            work->rotation[1] = angle;
                            angle = work->lower;
                            if (work->rotation[1] > angle) angle = work->rotation[1];
                            work->rotation[1] = angle;
                        }
                    }
                    if (work->resetting && current->channels[work->channel].reset_step) {
                        interp_set_step(work->interpolation);
                        work->rotation[1] = (s32)interp_track_value(work->interpolation, 0);
                        work->rotation[1] &= 0xffff;
                        if (work->rotation[1] >= 0x8000) work->rotation[1] = -(0x10000 - work->rotation[1]);
                    }
                }
            }
            ship_context_build_matrix(route_owners[work->side]->transform, context, 0, work->rotation, matrix);
            if (fire_first) {
                ship_cannon_display_fire(first, matrix, work->model->vector,
                            ship_gun_latch_no_index_event(work->model, &leader->channels[work->channel]));
                if (work->channel == 0) {
                    ship_numbered_effect_spawn(first->first, first->second, (s16)work->side);
                    work->first_handle = ship_numbered_effect_spawn(first->model, first->third, (s16)work->side);
                } else ship_numbered_effect_spawn(first->first, first->second, (s16)work->side);
            }
            if (fire_second) {
                ship_cannon_display_fire(second, matrix, work->model->vector,
                            ship_gun_latch_no_index_event(work->model, &leader->channels[work->channel]));
                if (work->channel == 0) {
                    ship_numbered_effect_spawn(second->first, second->second, (s16)work->side);
                    work->second_handle = ship_numbered_effect_spawn(second->model, second->third, (s16)work->side);
                } else ship_numbered_effect_spawn(second->first, second->second, (s16)work->side);
            }
            ship_cannon_display_pose(first, matrix, work->firing);
            if (work->first_id >= 0 && work->first_handle && first->owner && first->owner->data->finished) {
                first->owner->data->finished = 0;
                ship_effects_stop_all_forward(work->first_handle);
                work->first_handle = 0;
            }
            if (work->second_id >= 0) {
                ship_cannon_display_pose(second, matrix, work->firing | work->second_timer);
                if (work->second_handle && second->owner && second->owner->data->finished) {
                    second->owner->data->finished = 0;
                    ship_effects_stop_all_forward(work->second_handle);
                    work->second_handle = 0;
                }
            }
            if (!script_actor_step(self->context)) {
                if (context->animation) {
                    if (work->motion.wrap) {
                        if (work->motion.index == work->motion.target) work->motion.context->phase = 1.0f;
                        else work->motion.context->phase = work->motion.fallback;
                    }
                    if (!work->motion.wrap &&
                        work->motion.context->position >= (f32)work->motion.context->animation->duration - 1.0f) {
                        work->motion.context->phase = 0.0f;
                        work->motion.timer = 0;
                    }
                    ship_actor_draw_animated(context, matrix);
                } else ship_actor_draw_static(context, matrix);
            }
        }
        break;
    case 0xff: {
        work = context->work;
        interp_set_free(work->interpolation);
        ship_display_control_release_emitter(&work->second);
        ship_display_control_release_emitter(&work->first);
        arena_free_list0_clone(work);
        actor_script_state_free(self->context);
        if (context->resource) texture_cache_release_list(context->resource, 0);
        route_task_release(self);
        break;
    }
    }
}
