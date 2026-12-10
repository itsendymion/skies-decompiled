typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteOwner RouteOwner;
typedef struct RouteRecord RouteRecord;
typedef struct RouteList RouteList;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x6];
    f32 value_20;
    RouteObject* route_24;
};

struct RouteRecord {
    s32 count_00;
    s32 first_04;
    s32 second_08;
    u8 pad_0C[0x4];
    s32 fourth_10;
};

struct RouteOwner {
    u8 pad_00[0x10];
    RouteList* list_10;
    u8 pad_14[0x8];
    RouteRecord* record_1C;
};

struct RouteList {
    s32 count_00;
    u8 pad_04[0xC];
    s32 signed_value_10;
    u8 pad_14[0x10];
    u32 value_24;
};

struct RouteObject {
    u8 pad_00[0xE8];
    s32 field_E8;
    s32 field_EC;
    u8 pad_F0[0x10];
    void* field_100;
    u8 pad_104[0x8C];
    f32 value_190;
    u8 pad_194[0x34];
    RouteOwner* owner_1C8;
};

extern f32 lbl_80349BE0;
extern f32 lbl_80349BE4;
extern void route_object_shown(RouteObject* route);
extern void route_task_release(RouteTask* task);
extern void route_object_draw_with_textures(RouteObject* route);
extern void texture_cache_release_list(void* field, s32 arg1);
extern void texture_cache_register_list(void* field);

void textured_route_object_task(RouteTask* task) {
    RouteObject* route;
    RouteRecord* record;
    RouteList* list;
    u32 value;
    s32 field_value;
    s32 signed_value;

    route = task->route_24;
    route_object_shown(route);

    switch (task->state_19) {
    case 0:
    case 0xFE:
        if (route->field_100 != 0) {
            texture_cache_register_list(route->field_100);
        }

        record = route->owner_1C8->record_1C;
        if (record->count_00 > 0) {
            field_value = record->first_04;
        } else {
            field_value = 0;
        }
        route->field_E8 = field_value;
        record = route->owner_1C8->record_1C;
        if (record->count_00 > 1) {
            field_value = record->second_08;
        } else {
            field_value = 0;
        }
        route->field_EC = field_value;

        list = route->owner_1C8->list_10;
        if (list->count_00 > 8) {
            value = list->value_24;
        } else {
            value = 0;
        }
        route->value_190 = (f32)value / lbl_80349BE0;

        list = route->owner_1C8->list_10;
        if (list->count_00 > 3) {
            signed_value = list->signed_value_10;
        } else {
            signed_value = 0;
        }
        if (signed_value > 0) {
            task->value_20 = lbl_80349BE4 + (f32)signed_value;
        }
        task->state_19 = 10;
        break;

    case 10:
        route_object_draw_with_textures(route);
        break;

    case 0xFF:
        if (route->field_100 != 0) {
            texture_cache_release_list(route->field_100, 0);
        }
        route_task_release(task);
        break;
    }
}
