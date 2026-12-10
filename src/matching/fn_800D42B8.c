typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteGroup RouteGroup;
typedef struct RouteResource RouteResource;
typedef struct RouteMenuState RouteMenuState;
typedef struct RuntimeState RuntimeState;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    RouteObject *route_24;
};

struct RouteResource {
    u8 pad_00[0x06];
    u16 flags_06;
    u8 pad_08[0x14];
    void *link_1C;
    u8 pad_20[0x04];
    void *link_24;
    void *link_28;
    void *link_2C;
};

struct RouteGroup {
    u8 pad_00[0x04];
    u32 entry_04;
    u8 pad_08[0x08];
    void *entry_10;
};

struct RouteObject {
    u8 pad_000[0xB4];
    f32 position_B4[3];
    u8 pad_C0[0x28];
    void *path_E8;
    u8 pad_EC[0x70];
    f32 field_15C;
    u8 pad_160[0x20];
    s32 field_180;
    u8 pad_184[0x30];
    RouteResource *resource_1B4;
    u8 pad_1B8[0x10];
    RouteGroup *group_1C8;
    u8 pad_1CC[0x40];
    s32 field_20C;
    s32 field_210;
    s32 field_214;
    u8 pad_218[0x34];
    f32 phase_offset_24C;
    f32 phase_step_250;
    f32 phase_254;
    f32 phase_period_258;
};

struct RouteMenuState {
    u8 pad_00[0x04];
    s32 route_id_04;
    signed char route_letter_08;
};

struct RuntimeState {
    u8 pad_00[0xE8];
    u32 flags_E8;
};

extern RouteMenuState party_route;
extern RouteTask *field_route_task;
extern RuntimeState event_flag_bits;
extern const f32 lbl_8034943C;
extern const f32 lbl_80349454;
extern const f32 lbl_80349458;
extern const f32 lbl_8034945C;
extern const f32 lbl_80349460;

extern void route_task_release_models(RouteTask *task);
extern void fade_layer_object_shown(RouteObject *route);
extern void path_follower_place_from_lead(RouteObject *route);
extern void path_follower_setup(RouteObject *route);
extern RouteResource *collision_resource_find(u16 first, u16 second);
extern void pool_resource_set_matrices(RouteResource *resource);
extern void pool_resource_moved(RouteResource *resource);
extern int words_blocks_equal(const void *left, const void *right, s32 count);
extern void route_object_draw_plain_wrapped(RouteObject *route);
extern void *stage_block_find_or_allocate(u16 entry_id, u32 size);

void bobbing_follower_lead_task(RouteTask *task)
{
    RouteObject *route;

    route = task->route_24;
    fade_layer_object_shown(route);

    switch (task->state_19) {
    case 0:
    case 0xFE:
        path_follower_setup(route);
        if (route->path_E8 != 0) {
            s32 special = 0;

            if (party_route.route_id_04 == 0x6B) {
                if (party_route.route_letter_08 == 'd') {
                    special = 1;
                }
            } else if (party_route.route_id_04 == 0xD1 &&
                       party_route.route_letter_08 == 'a') {
                special = 1;
            }
            if (special != 0) {
                RouteTask *global_task = field_route_task;
                RouteObject *global_route = global_task->route_24;

                global_route->group_1C8 = route->group_1C8;
                global_route->phase_254 = route->phase_254;
                global_task->state_19 = 3;
                task->state_19 = 1;
                break;
            }
        }
        task->state_19 = 3;
        break;

    case 1:
        if (field_route_task->state_19 != 4) {
            break;
        }
        path_follower_place_from_lead(route);
        if (route->group_1C8 != 0) {
            RouteResource *resource;

            resource = collision_resource_find(0xFFFF, (u16)route->group_1C8->entry_04);
            route->resource_1B4 = resource;
            if (resource != 0) {
                resource->link_1C = (u8 *)route + 0x38;
                resource->link_24 = (u8 *)route + 0x44;
                resource->link_28 = (u8 *)route + 0xB4;
                resource->link_2C = (u8 *)route + 0xC0;
                pool_resource_set_matrices(resource);
            }
        }
        task->state_19 = 2;
        break;

    case 2:
        if (route->resource_1B4 != 0) {
            pool_resource_moved(route->resource_1B4);
        }
        path_follower_place_from_lead(route);
        if ((event_flag_bits.flags_E8 & 1) != 0) {
            f32 zero = 0.0f;

            route->phase_254 =
                route->phase_254 + route->phase_offset_24C;
            if (zero <= route->phase_offset_24C) {
                if (route->phase_254 > (f32)route->field_210) {
                    route->phase_254 -= (f32)route->field_210;
                }
            } else if (route->phase_254 < zero) {
                route->phase_254 += (f32)route->field_210;
            }
        }
        if ((event_flag_bits.flags_E8 & 1) == 0) {
            route->position_B4[1] =
                route->position_B4[1] + route->field_15C;
        } else {
            if (route->field_180 <= 0) {
                if (route->field_214 == 0) {
                    route->field_214++;
                    route->field_15C = lbl_80349454;
                    route->field_180 = 5;
                } else {
                    route->field_214 = 0;
                    route->field_15C = lbl_80349458;
                    route->field_180 = 30;
                }
            } else {
                route->field_180--;
            }
            route->position_B4[1] =
                route->position_B4[1] + route->field_15C;
            {
                f32 velocity = route->field_15C;
                f32 zero = 0.0f;

                if (lbl_80349458 < velocity) {
                    route->field_15C = lbl_8034945C;
                } else if (lbl_80349460 > velocity) {
                    route->field_15C = zero;
                } else if (zero < velocity) {
                    route->field_15C = lbl_80349460;
                } else if (zero > velocity) {
                    route->field_15C = zero;
                }
            }
        }

        {
            RouteResource *resource = route->resource_1B4;

            if (resource != 0) {
                if (words_blocks_equal(resource->link_24, (u8 *)resource + 0x48,
                                0x0C) == 0) {
                    resource->flags_06 |= 1;
                }
                if (words_blocks_equal(resource->link_28, (u8 *)resource + 0x54,
                                0x0C) == 0 ||
                    words_blocks_equal(resource->link_2C, (u8 *)resource + 0x60,
                                0x0C) == 0) {
                    resource->flags_06 |= 2;
                }
            }
        }
        route_object_draw_plain_wrapped(route);
        break;

    case 3:
        route_object_draw_plain_wrapped(route);
        break;

    default:
        {
            void *record = stage_block_find_or_allocate(
                (u16)route->group_1C8->entry_04, 0x0C);

            *(f32 *)record = route->phase_254;
            *(s32 *)((u8 *)record + 4) = route->field_180;
            *(f32 *)((u8 *)record + 8) = route->field_15C;
            route_task_release_models(task);
        }
        break;
    }
}
