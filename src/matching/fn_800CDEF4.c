typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800CDEF4Task Fn800CDEF4Task;
typedef struct Fn800CDEF4Route Fn800CDEF4Route;
typedef struct Fn800CDEF4State Fn800CDEF4State;
typedef struct Fn800CDEF4Controller Fn800CDEF4Controller;
typedef struct Fn800CDEF4Record Fn800CDEF4Record;

struct Fn800CDEF4Task {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn800CDEF4Route *route_24;
};

struct Fn800CDEF4State {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    Fn800CDEF4Route *route_24;
};

struct Fn800CDEF4Record {
    u8 pad_00[0x24];
    s32 field_24;
};

struct Fn800CDEF4Controller {
    u8 pad_00[0x10];
    Fn800CDEF4Record *record_10;
};

struct Fn800CDEF4Route {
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
    Fn800CDEF4Controller *controller_1C8;
    u8 pad_1CC[0x30];
    s16 field_1FC;
    u8 pad_1FE[0x02];
    s16 field_200;
};

extern f32 lbl_803492A8;
extern void field_object_select_model(Fn800CDEF4Route *route, int index);
extern u32 actor_record_motion_entry(Fn800CDEF4Route *route, u32 index);
extern void object_textures_register(Fn800CDEF4Route *route);
extern void route_object_draw_with_textures(Fn800CDEF4Route *route);
extern void route_task_release_models(Fn800CDEF4Task *task);

void lobbed_burst_part_task(Fn800CDEF4Task *task) {
    Fn800CDEF4State *state = *(Fn800CDEF4State **)((u8 *)task + 0x08);
    Fn800CDEF4Route *route = task->route_24;
    Fn800CDEF4Route *source;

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
