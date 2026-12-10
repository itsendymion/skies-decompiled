typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef int s32;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteRecord RouteRecord;
typedef struct RouteResource RouteResource;
typedef struct RouteNode RouteNode;
typedef struct RouteObject RouteObject;
typedef struct RouteOption RouteOption;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 value_20;
    RouteRecord* record_24;
};

struct RouteResource {
    RouteNode* node_00;
    void* object_04;
};

struct RouteNode {
    u8 pad_00[0x08];
    void* object_08;
};

struct RouteRecord {
    u8 pad_000[0x100];
    RouteResource* resource_100;
    u8 pad_104[0x06C];
    u16 half_170;
    u16 half_172;
    u8 pad_174[0x02];
    u16 half_176;
    u8 pad_178[0x02];
    u16 half_17A;
    u8 pad_17C[0x10];
    f32 value_18C;
    f32 value_190;
};

struct RouteOption {
    s32 kind_00;
    u8 pad_04[0x10];
    u32 flags_14;
};

struct RouteObject {
    u8 pad_00[0x1C8];
    RouteOption* option_1C8;
};

extern f32 fog_near;
extern f32 fog_far;
extern f32 view_near;
extern f32 lbl_80349C78;
extern f32 lbl_80349C7C;

typedef struct RouteWarpMenuState {
    s32 field_00;
    u8 pad_04[0x04];
    u8 route_letter_08;
    u8 pad_09[0x07];
} RouteWarpMenuState;
extern RouteWarpMenuState party_route;

extern void clip_planes_push(void);
extern void clip_planes_pop(void);
extern void actor_script_state_create(RouteTask* task);
extern void script_handler_install(RouteRecord* record, s32 id, void* callback);
extern void texture_cache_register_list(void* object);
extern s32 script_actor_step(RouteRecord* record);
extern s32 fade_layer_object_shown(RouteRecord* record);
extern void route_object_draw_animated_model(RouteRecord* record, s32 arg1, void* object);
extern void actor_script_state_free(RouteRecord* record);
extern void texture_cache_release_list(RouteResource* resource, s32 value);
extern void route_task_release(RouteTask* task);
extern s32 motscpt_callback13(RouteTask* task, RouteRecord* record);
extern void view_set_near_far(f32 arg0, f32 arg1);

void motscpt_route_task(RouteTask* task) {
    RouteRecord* record;
    RouteRecord* initRecord;
    RouteOption* option;
    RouteResource* resource;
    s32 flags;
    f32 zero;

    record = task->record_24;
    clip_planes_push();

    option = ((RouteObject*)record)->option_1C8;
    option = *(RouteOption**)((u8*)option + 0x10);
    if (option->kind_00 > 4) {
        flags = option->flags_14;
    } else {
        flags = 0;
    }
    if ((flags & 4) != 0) {
        fog_near = view_near;
        fog_far = lbl_80349C7C;
        view_set_near_far(view_near, lbl_80349C7C);
    }

    switch (task->state_19) {
    case 0:
    case 0xFE:
        actor_script_state_create(task);
        script_handler_install(record, 0x0D, motscpt_callback13);
        initRecord = task->record_24;
        initRecord->half_172 = 0;
        initRecord->half_170 = 0;
        texture_cache_register_list(initRecord->resource_100);
        zero = lbl_80349C78;
        initRecord->value_190 = zero;
        initRecord->value_18C = zero;
        task->state_19 = 1;
        option = ((RouteObject*)record)->option_1C8;
        option = *(RouteOption**)((u8*)option + 0x10);
        if (option->kind_00 > 3) {
            flags = *(s32*)((u8*)option + 0x10);
        } else {
            flags = 0;
        }
        if (flags > 0) {
            task->value_20 = (f32)(-(s32)flags);
        }
        /* fall through */
    case 1:
        if (script_actor_step(record) != 0) {
            break;
        }
        if (party_route.field_00 == 0x223) {
            if (record->half_17A != 0xAFC8) {
                if (record->half_17A == 0xAFC8) {
                    record->half_176 = 0x18000;
                }
            }
        }
        if (fade_layer_object_shown(record) == 1) {
            resource = record->resource_100;
            if (resource != 0) {
                route_object_draw_animated_model(record, 0, resource->object_04);
            } else {
                route_object_draw_animated_model(record, 0, 0);
            }
        }
        break;
    case 2:
    case 0xFF:
        actor_script_state_free(record);
        resource = record->resource_100;
        if (resource != 0 && resource->node_00->object_08 != 0) {
            texture_cache_release_list(resource, 0);
        }
        route_task_release(task);
        break;
    }

    clip_planes_pop();
}
