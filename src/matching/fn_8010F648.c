typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn8010F648Owner Fn8010F648Owner;
typedef struct Fn8010F648Object Fn8010F648Object;
typedef struct Fn8010F648List Fn8010F648List;
typedef struct Fn8010F648Group Fn8010F648Group;
typedef struct Fn8010F648Ship Fn8010F648Ship;
typedef struct Fn8010F648Resource Fn8010F648Resource;

struct Fn8010F648Owner {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8010F648Object *child_24;
};

struct Fn8010F648List {
    s32 count_00;
    u8 pad_04[0x20];
    s32 value_24;
    s32 value_28;
    s32 value_2C;
    u8 pad_30[4];
    s32 value_34;
};

struct Fn8010F648Group {
    u8 pad_00[0x10];
    Fn8010F648List *list_10;
    u8 pad_14[0x30];
    f32 x_44;
    f32 y_48;
    f32 z_4C;
};

struct Fn8010F648Object {
    u8 pad_000[0x38];
    f32 x_038;
    f32 y_03C;
    f32 z_040;
    s32 rotation_044[3];
    u8 pad_050[0xB0];
    void *resource_100;
    f32 saved_x_104;
    f32 saved_y_108;
    f32 saved_z_10C;
    u8 pad_110[0x6A];
    u16 selector_17A;
    u8 pad_17C[0x40];
    void *resource_1BC;
    u8 pad_1C0[0x8];
    Fn8010F648Group *group_1C8;
};

struct Fn8010F648Ship {
    u8 pad_00[0x24];
    Fn8010F648Object *route_24;
};

struct Fn8010F648Resource {
    u8 pad_00[0x1C];
    void *position_1C;
    u8 pad_20[4];
    void *rotation_24;
};

extern const char lbl_802B30FC[];
extern u32 event_flag_bits[];
extern const f32 lbl_80349DA8;

extern Fn8010F648Ship *field_record_spawned_object(u32 key);
extern void debug_print_compiled_out(const char *format, ...);
extern void texture_cache_register_list(void *resource);
extern void *collision_resource_find(u16 first, u16 second);
extern void actor_script_state_create(Fn8010F648Owner *owner);
extern s32 script_actor_step(Fn8010F648Object *child);
extern void actor_script_state_free(Fn8010F648Object *child);
extern void field_object_release_model(Fn8010F648Owner *owner);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void collision_list_update_world(void *resource);

void carried_object_route_task(Fn8010F648Owner *owner)
{
    Fn8010F648Object *route;
    Fn8010F648Object *child;
    Fn8010F648Ship *ship;
    Fn8010F648List *list;
    Fn8010F648Resource *resource;
    s32 id;
    s32 enabled;
    f32 value;

    child = owner->child_24;

    list = child->group_1C8->list_10;
    if (list->count_00 > 8) {
        id = list->value_24;
    } else {
        id = 0;
    }
    ship = field_record_spawned_object(id);
    if (ship == 0) {
        debug_print_compiled_out(lbl_802B30FC);
    }
    route = ship->route_24;

    switch (owner->state_19) {
    case 0:
    case 0xFE:
        if (child->resource_100 != 0) {
            texture_cache_register_list(child->resource_100);
        }
        resource = collision_resource_find(0xFFFF, child->selector_17A);
        resource->position_1C = &child->x_038;
        resource->rotation_24 = &child->rotation_044;
        if (route->group_1C8->list_10->count_00 > 12) {
            id = route->group_1C8->list_10->value_34;
        } else {
            id = 0;
        }
        if (id != -1) {
            enabled = event_flag_bits[(u32)id >> 5] &
                      (1U << ((u32)id & 0x1F));
            enabled = (u32)(-enabled | enabled) >> 31;
            if (enabled) {
                if (route->group_1C8->list_10->count_00 > 8) {
                    id = route->group_1C8->list_10->value_24;
                } else {
                    id = 0;
                }
                value = (f32)id;
                route->x_038 = value;
                route->saved_x_104 = value;
                if (route->group_1C8->list_10->count_00 > 9) {
                    id = route->group_1C8->list_10->value_28;
                } else {
                    id = 0;
                }
                value = (f32)id;
                route->y_03C = value;
                route->saved_y_108 = value;
                if (route->group_1C8->list_10->count_00 > 10) {
                    id = route->group_1C8->list_10->value_2C;
                } else {
                    id = 0;
                }
                value = (f32)id;
                route->z_040 = value;
                route->saved_z_10C = value;
                value = route->x_038;
                child->x_038 = value;
                child->saved_x_104 = value;
                value = lbl_80349DA8 + route->y_03C;
                child->y_03C = value;
                child->saved_y_108 = value;
                value = route->z_040;
                child->z_040 = value;
                child->saved_z_10C = value;
            } else {
                value = child->group_1C8->x_44;
                child->x_038 = value;
                child->saved_x_104 = value;
                value = child->group_1C8->y_48;
                child->y_03C = value;
                child->saved_y_108 = value;
                value = child->group_1C8->z_4C;
                child->z_040 = value;
                child->saved_z_10C = value;
                value = route->group_1C8->x_44;
                route->x_038 = value;
                route->saved_x_104 = value;
                value = route->group_1C8->y_48;
                route->y_03C = value;
                route->saved_y_108 = value;
                value = route->group_1C8->z_4C;
                route->z_040 = value;
                route->saved_z_10C = value;
            }
        }
        actor_script_state_create(owner);
        owner->state_19 = 1;
        break;
    case 1:
        if (script_actor_step(owner->child_24) == 0) {
            collision_list_update_world(child->resource_1BC);
        }
        break;
    case 0xFF:
        actor_script_state_free(owner->child_24);
        if (child->resource_100 != 0) {
            texture_cache_release_list(child->resource_100, 0);
        }
        field_object_release_model(owner);
        break;
    }
}
