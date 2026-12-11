typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct LobbedFragmentTaskTask LobbedFragmentTaskTask;
typedef struct LobbedFragmentTaskState LobbedFragmentTaskState;
typedef struct LobbedFragmentTaskRoute LobbedFragmentTaskRoute;
typedef struct LobbedFragmentTaskResource LobbedFragmentTaskResource;
typedef struct LobbedFragmentTaskAnimation LobbedFragmentTaskAnimation;

struct LobbedFragmentTaskTask {
    u8 pad_00[0x08];
    LobbedFragmentTaskState *state_08;
    u8 pad_0C[0x0D];
    u8 status_19;
    u8 pad_1A[0x0A];
    LobbedFragmentTaskRoute *route_24;
};

struct LobbedFragmentTaskState {
    u8 pad_00[0x18];
    u8 flags_18;
};

struct LobbedFragmentTaskResource {
    u8 pad_00[0x18];
    s16 frame_count_18;
};

struct LobbedFragmentTaskAnimation {
    s16 frame;
};

struct LobbedFragmentTaskRoute {
    u8 pad_000[0x1C];
    f32 field_01C;
    u8 pad_020[0x18];
    f32 position_038[3];
    u32 field_044;
    u32 field_048;
    u32 field_04C;
    f32 field_050;
    f32 field_054;
    f32 field_058;
    f32 field_05C;
    f32 field_060;
    f32 field_064;
    u8 pad_068[0x08];
    u32 field_070;
    u8 pad_074[0x70];
    void *field_0E4;
    u8 pad_0E8[0x34];
    f32 field_11C;
    f32 field_120;
    f32 field_124;
    u8 pad_128[0x34];
    f32 field_15C;
    u8 pad_160[0x0E];
    s16 field_16E;
    u8 pad_170[0x10];
    s32 field_180;
    u8 pad_184[0x28];
    void *field_1AC;
    LobbedFragmentTaskAnimation *field_1B0;
};

extern void route_task_release_models(LobbedFragmentTaskTask *task);
extern void lobbed_fragment_setup(LobbedFragmentTaskRoute *route);
extern int route_update_simple_draw_and_animate(LobbedFragmentTaskRoute *route);
extern int route_object_draw_plain_wrapped(LobbedFragmentTaskRoute *route);
extern const f32 lbl_803492E8;

void lobbed_fragment_task(LobbedFragmentTaskTask *task) {
    LobbedFragmentTaskState *state = task->state_08;
    LobbedFragmentTaskRoute *route = task->route_24;

    if ((state->flags_18 & 0x40) != 0) {
        task->status_19 = 0xFF;
    }

    switch (task->status_19) {
    case 0:
    case 0xFE:
        lobbed_fragment_setup(route);
        task->status_19 = 1;
        break;
    case 1:
        if (route->field_1B0 != 0) {
            route_update_simple_draw_and_animate(route);
            route->field_1B0->frame++;
            if (route->field_1B0->frame >=
                ((LobbedFragmentTaskResource *)route->field_1AC)->frame_count_18) {
                route->field_1B0->frame = 0;
            }
        } else {
            route_object_draw_plain_wrapped(route);
        }

        if (route->field_180 > 0) {
            route->position_038[0] += route->field_05C;
            route->position_038[1] += route->field_060;
            route->position_038[2] += route->field_064;
            route->field_060 += route->field_15C;
            route->field_01C +=
                (lbl_803492E8 - route->field_01C) /
                (f32)route->field_180;
            route->field_050 += route->field_11C;
            route->field_054 += route->field_120;
            route->field_058 += route->field_124;
            route->field_04C += route->field_070;
            route->field_180--;
        } else {
            task->status_19 = 3;
        }
        break;
    default:
        route_task_release_models(task);
        break;
    }
}
