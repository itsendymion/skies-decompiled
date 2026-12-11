typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct LobbedBurstPartTaskTask LobbedBurstPartTaskTask;
typedef struct LobbedBurstPartTaskRoute LobbedBurstPartTaskRoute;
typedef struct LobbedBurstPartTaskState LobbedBurstPartTaskState;
typedef struct LobbedBurstPartTaskController LobbedBurstPartTaskController;
typedef struct LobbedBurstPartTaskRecord LobbedBurstPartTaskRecord;

struct LobbedBurstPartTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    LobbedBurstPartTaskRoute *route_24;
};

struct LobbedBurstPartTaskState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    LobbedBurstPartTaskRoute *route_24;
};

struct LobbedBurstPartTaskRecord {
    u8 pad_00[0x24];
    s32 field_24;
};

struct LobbedBurstPartTaskController {
    u8 pad_00[0x10];
    LobbedBurstPartTaskRecord *record_10;
};

struct LobbedBurstPartTaskRoute {
    u8 pad_00[0xE8];
    u32 field_E8;
    u32 field_EC;
    u8 pad_F0[0x94];
    s32 field_184;
    u8 pad_188[0x08];
    f32 field_190;
    u8 pad_194[0x04];
    s32 field_198;
    u8 pad_19C[0x2C];
    LobbedBurstPartTaskController *controller_1C8;
    u8 pad_1CC[0x30];
    s16 field_1FC;
    u8 pad_1FE[0x02];
    s16 field_200;
};

extern f32 lbl_803492A8;
extern void field_object_select_model(LobbedBurstPartTaskRoute *route, int index);
extern u32 actor_record_motion_entry(LobbedBurstPartTaskRoute *route, u32 index);
extern void object_textures_register(LobbedBurstPartTaskRoute *route);
extern void route_object_draw_with_textures(LobbedBurstPartTaskRoute *route);
extern void route_task_release_models(LobbedBurstPartTaskTask *task);

void lobbed_burst_part_task(LobbedBurstPartTaskTask *task) {
    LobbedBurstPartTaskState *state = *(LobbedBurstPartTaskState **)((u8 *)task + 0x08);
    LobbedBurstPartTaskRoute *route = task->route_24;
    LobbedBurstPartTaskRoute *source;

    if ((state->flags_18 & 0x40) == 0) {
        source = state->route_24;
    } else {
        source = 0;
        task->state_19 = 0xFF;
    }

    switch (task->state_19) {
    case 0:
    case 0xFE:
        {
            s32 index = route->field_200 % 3;
            field_object_select_model(route, index);
            route->field_E8 = actor_record_motion_entry(route, index);
            route->field_EC = actor_record_motion_entry(route, index + 3);
            route->field_190 =
                lbl_803492A8 * (f32)route->controller_1C8->record_10->field_24;
            object_textures_register(route);
            task->state_19 = 1;
        }
        break;
    case 1:
        if (source->field_184 == 0) {
            route_object_draw_with_textures(route);
            if (route->field_198 != 0) {
                task->state_19 = 3;
            }
        } else {
            task->state_19 = 3;
        }
        break;
    default:
        if (source != 0) {
            source->field_1FC--;
        }
        route_task_release_models(task);
        break;
    }
}
