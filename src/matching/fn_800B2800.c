typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct TimelineStepDispatchStep {
    s32 index_00;
    s32 frame_04;
    u32 weight_08;
    s32 mode_0C;
    s32 value_10;
} TimelineStepDispatchStep;

typedef struct TimelineStepDispatchSpec {
    u32 count_00;
    u32 id_04;
    u32 length_08;
    void *loop_0C;
    u8 pad_10[0x14];
    TimelineStepDispatchStep steps_24[1];
} TimelineStepDispatchSpec;

typedef struct TimelineStepDispatchNode {
    u8 pad_00[0x10];
    TimelineStepDispatchSpec *spec_10;
} TimelineStepDispatchNode;

typedef struct TimelineStepDispatchRoute {
    u8 pad_000[0x1C8];
    TimelineStepDispatchNode *node_1C8;
    u8 pad_1CC[0x2E];
    s8 pending_1FA;
    u8 pad_1FB[0x33];
    u16 frame_22E;
    u16 length_230;
    u8 pad_232[0x36];
    void *owner_268;
} TimelineStepDispatchRoute;

typedef struct TimelineStepDispatchTask {
    u8 pad_00[0x19];
    u8 state_19;
} TimelineStepDispatchTask;

extern s32 script_actor_step(TimelineStepDispatchRoute *route);
extern void *actor_find_by_id(u16 identifier);
extern void radial_mesh_node_start_change(void *owner, s32 index, s32 amount, s32 value, f32 weight);
extern void radial_mesh_node_reset(void *owner, s32 index, s32 value, f32 weight);

void timeline_step_dispatch(TimelineStepDispatchTask *task, TimelineStepDispatchRoute *route)
{
    TimelineStepDispatchSpec *spec;
    TimelineStepDispatchStep *step;
    u32 limit;
    s32 i;
    f32 weight;
    s32 index;
    s32 frame;
    s32 value;
    s32 mode;

    limit = 7;
    spec = route->node_1C8->spec_10;
    script_actor_step(route);
    if (route->pending_1FA != 0) {
        route->owner_268 = actor_find_by_id(spec->id_04 & 0xFFFF);
        route->frame_22E = 0;
        route->length_230 = spec->length_08;
        route->pending_1FA = 0;
    }
    if (route->frame_22E >= route->length_230) {
        if (spec->loop_0C != 0) {
            route->frame_22E = 0;
        } else {
            task->state_19 = 1;
        }
    }
    step = route->node_1C8->spec_10->steps_24;
    for (i = 0; i < 0x30; i++) {
        limit += 4;
        if (route->node_1C8->spec_10->count_00 < limit) {
            break;
        }
        index = step->index_00;
        frame = step->frame_04;
        mode = step->mode_0C;
        value = step->value_10;
        weight = 0.01f * (f32)step->weight_08;
        step++;
        if (weight <= 0.0f || weight > 1.0f) {
            weight = 1.0f;
        }
        if (index != 0 && value != 0 && frame == route->frame_22E) {
            if (mode != 0) {
                radial_mesh_node_start_change(route->owner_268, index - 1, mode, value, weight);
            } else {
                radial_mesh_node_reset(route->owner_268, index - 1, value, weight);
            }
        }
    }
    route->frame_22E++;
}
