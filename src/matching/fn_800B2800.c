typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800B2800Step {
    s32 index_00;
    s32 frame_04;
    u32 weight_08;
    s32 mode_0C;
    s32 value_10;
} Fn800B2800Step;

typedef struct Fn800B2800Spec {
    u32 count_00;
    u32 id_04;
    u32 length_08;
    void *loop_0C;
    u8 pad_10[0x14];
    Fn800B2800Step steps_24[1];
} Fn800B2800Spec;

typedef struct Fn800B2800Node {
    u8 pad_00[0x10];
    Fn800B2800Spec *spec_10;
} Fn800B2800Node;

typedef struct Fn800B2800Route {
    u8 pad_000[0x1C8];
    Fn800B2800Node *node_1C8;
    u8 pad_1CC[0x2E];
    s8 pending_1FA;
    u8 pad_1FB[0x33];
    u16 frame_22E;
    u16 length_230;
    u8 pad_232[0x36];
    void *owner_268;
} Fn800B2800Route;

typedef struct Fn800B2800Task {
    u8 pad_00[0x19];
    u8 state_19;
} Fn800B2800Task;

extern s32 script_actor_step(Fn800B2800Route *route);
extern void *actor_find_by_id(u16 identifier);
extern void radial_mesh_node_start_change(void *owner, s32 index, s32 amount, s32 value, f32 weight);
extern void radial_mesh_node_reset(void *owner, s32 index, s32 value, f32 weight);

void timeline_step_dispatch(Fn800B2800Task *task, Fn800B2800Route *route)
{
    Fn800B2800Spec *spec;
    Fn800B2800Step *step;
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
