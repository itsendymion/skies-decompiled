typedef signed short s16;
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
    u32 flags_14;
    u8 pad_18[0xC];
    s32 first_24;
    s32 second_28;
    u32 value_2C;
};

struct RouteObject {
    u8 pad_00[0x1C];
    f32 value_1C;
    u8 pad_20[0xC4];
    void* field_E4;
    s32 field_E8;
    s32 field_EC;
    u8 pad_F0[0x10];
    void* field_100;
    u8 pad_104[0x8C];
    f32 value_190;
    u8 pad_194[0x34];
    RouteOwner* owner_1C8;
};

typedef struct RouteInput {
    s32 code_00;
    u8 pad_04[0x4];
    u8 key_08;
} RouteInput;

extern f32 lbl_80349BE0;
extern f32 lbl_80349BE4;
extern const f32 lbl_80349BF8;
extern RouteInput party_route;

extern void route_object_shown(RouteObject* route);
extern void route_task_release(RouteTask* task);
extern void route_object_draw_with_textures(RouteObject* route);
extern void texcoord_clear_tree_flags(void* field);
extern void texcoord_translate_tree(void *object, s16 first, s16 second, s32 mode);
extern void actor_script_state_create(RouteTask* task);
extern s32 script_actor_step(RouteObject* route);
extern void actor_script_state_free(RouteObject* route);
extern void texture_cache_release_list(void* field, s32 arg1);
extern void texture_cache_register_list(void* field);
extern void material_set_draw_parameters(s32, s32, s32, s32, s32, s32);

void scripted_scrolling_object_task(RouteTask* task) {
    RouteObject* route;
    RouteRecord* record;
    RouteList* list;
    u32 value;
    s32 field_value;
    s32 signed_value;
    s32 kind;
    s16 first;
    s16 second;
    u32 flags;
    s32 count;

    route = task->route_24;
    route_object_shown(route);
    switch (task->state_19) {
    case 0:
    case 0xFE:
        if (route->field_100 != 0) {
            texture_cache_register_list(route->field_100);
        }
        texcoord_clear_tree_flags(route->field_E4);
        actor_script_state_create(task);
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
        if (list->count_00 > 10) {
            value = list->value_2C;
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
        if (party_route.code_00 == 0x74 && (s32)party_route.key_08 == 0x63 &&
            route->value_1C <= lbl_80349BF8) {
            script_actor_step(task->route_24);
            break;
        }
        count = route->owner_1C8->list_10->count_00;
        first = count > 8 ? route->owner_1C8->list_10->first_24 : 0;
        second = count > 9 ? route->owner_1C8->list_10->second_28 : 0;
        kind = -1;
        if (first != 0 && second != 0) {
            kind = 2;
        } else if (first != 0) {
            kind = 0;
        } else if (second != 0) {
            kind = 1;
        }
        if (kind != -1) {
            texcoord_translate_tree(route->field_E4, first, second, kind);
        }
        if (script_actor_step(task->route_24) == 0) {
            list = route->owner_1C8->list_10;
            if (list->count_00 > 4) {
                flags = list->flags_14;
            } else {
                flags = 0;
            }
            if (flags & 4) {
                material_set_draw_parameters(6, 0x80, 0, 6, 0x80, 1);
                route_object_draw_with_textures(route);
                material_set_draw_parameters(4, 0, 0, 7, 0, 1);
            } else {
                route_object_draw_with_textures(route);
            }
        }
        break;
    case 0xFF:
        if (route->field_100 != 0) {
            texture_cache_release_list(route->field_100, 0);
        }
        actor_script_state_free(task->route_24);
        route_task_release(task);
        break;
    }
}
