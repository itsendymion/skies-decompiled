typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteBackref RouteBackref;
typedef struct RouteBackrefOption RouteBackrefOption;
typedef struct RouteBackrefResource RouteBackrefResource;

struct RouteTask {
    void* callback_00;
    u8 pad_04[0x20];
    RouteObject* route_24;
};

struct RouteObject {
    u8 pad_000[0x4];
    void* field_004;
    u8 pad_008[0x24];
    void* field_02C;
    u8 pad_030[0x8];
    float x_038;
    float y_03C;
    float z_040;
    s32 field_044;
    s32 field_048;
    s32 field_04C;
    float field_050;
    float field_054;
    float field_058;
    u8 pad_05C[0x88];
    void* field_0E4;
    void* field_0E8;
    u8 pad_0EC[0x14];
    void* field_100;
    u8 pad_104[0x6A];
    u16 field_16E;
    u8 pad_170[0x6];
    u16 field_176;
    u16 selector_178;
    u16 field_17A;
    u32 field_17C;
    u8 pad_180[0x48];
    RouteBackref* backref_1C8;
};

struct RouteBackrefOption {
    s32 count_00;
    u8 pad_04[0x14];
    u32 field_18;
    u32 field_1C;
    u32 field_20;
};

struct RouteBackrefResource {
    void* field_00;
    void* field_04;
};

struct RouteBackref {
    u8 pad_00[0x4];
    u32 field_04;
    u8 pad_08[0x8];
    RouteBackrefOption* option_10;
    u8 pad_14[0x8];
    RouteBackrefResource* resource_1C;
    u8 pad_20[0x18];
    RouteTask* task_38;
    s8 active_3C;
    u8 pad_3D[0x7];
    float x_44;
    float y_48;
    float z_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
};

extern const float lbl_80349B10;

extern void battle_ship_link_route_object(void);
extern u32 battle_issue_next_id(void);
extern void* field_record_model_textures(void** out, RouteBackref* backref, s32 index);
extern void ship_crew_entry_register(RouteTask* task);
extern void collision_list_build_attach(RouteBackref* backref, RouteObject* route);

RouteTask* spawned_task_init_object(RouteTask* task, u16 selector, RouteBackref* backref) {
    RouteObject* route = task->route_24;
    RouteBackrefOption* option;
    RouteBackrefResource* resource;
    u32 value;
    float scale;

    if (backref->active_3C == 0) {
        route->backref_1C8 = backref;
        if (backref->task_38 == 0) {
            backref->task_38 = task;
        }
        backref->active_3C = 1;
    } else {
        route->backref_1C8 = backref;
    }

    if (task->callback_00 == battle_ship_link_route_object) {
        route->field_17C = backref->field_04;
        backref->field_04 = battle_issue_next_id();
    }

    route->selector_178 = selector;
    scale = lbl_80349B10;
    route->field_17A = backref->field_04;
    route->x_038 = backref->x_44;
    route->y_03C = backref->y_48;
    route->z_040 = backref->z_4C;
    route->field_044 = scale * backref->field_50;
    route->field_048 = scale * backref->field_54;
    route->field_04C = scale * backref->field_58;
    route->field_050 = backref->field_5C;
    route->field_054 = backref->field_60;
    route->field_058 = backref->field_64;

    option = backref->option_10;
    if (option != 0) {
        if (option->count_00 > 5) {
            value = option->field_18;
        } else {
            value = 0;
        }
        route->field_176 = value;

        if ((s32)(u8)route->field_176 >= 9) {
            route->field_004 = 0;
            route->field_176 -= 9;
        }

        if (option->count_00 > 6) {
            value = option->field_1C;
        } else {
            value = 0;
        }
        if (value != 0) {
            route->field_02C = 0;
        }

        if (option->count_00 > 7) {
            value = option->field_20;
        } else {
            value = 0;
        }
        route->field_16E = value;
    }

    route->field_0E4 = 0;
    route->field_100 = 0;
    if (backref != 0) {
        route->field_0E4 = field_record_model_textures(&route->field_100, backref, 0);
        resource = backref->resource_1C;
        if (resource->field_00 != 0 && resource->field_04 != 0) {
            route->field_0E8 = resource->field_04;
        }
        collision_list_build_attach(backref, route);
    }

    ship_crew_entry_register(task);
    return task;
}
