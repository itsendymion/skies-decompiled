typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteRecord RouteRecord;
typedef struct RouteController RouteController;
typedef struct RouteList RouteList;
typedef struct RouteMirror RouteMirror;
typedef struct Vec3f Vec3f;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    RouteRecord *record_24;
};

struct RouteList {
    u32 count_00;
    void *entries_04[1];
};

struct RouteController {
    u8 pad_00[0x1C];
    RouteList *list_1C;
};

struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
};

struct RouteMirror {
    u8 pad_00[0x18];
    Vec3f *pos_18;
    u8 pad_1C[0x04];
    Vec3f *rot_20;
};

struct RouteRecord {
    u8 pad_000[0x1C];
    f32 field_01C;
    u8 pad_020[0x18];
    Vec3f pos_038;
    u32 rot_044[3];
    u8 pad_050[0x120];
    u16 index_170;
    u8 pad_172[0x4A];
    RouteMirror *mirror_1BC;
    u8 pad_1C0[0x08];
    RouteController *controller_1C8;
};

extern const f32 lbl_80349A6C;
extern s32 npc_route_input_blocked;
extern s32 stick_input_locked;

extern s32 script_actor_step(RouteRecord *record);
extern s32 fade_layer_object_shown(RouteRecord *record);
extern void standing_actor_idle_loop(RouteRecord *record);
extern void roaming_actor_machine(RouteRecord *record);
extern void shuttle_actor_machine(RouteRecord *record);
extern void wandering_actor_machine(RouteRecord *record);
extern void actor_record_motion_restart(RouteRecord *record, u16 index);
extern void follower_place_beside_ship(RouteRecord *record);
extern void route_object_draw_with_textures(RouteRecord *record);
extern void controller_table_nonempty(RouteRecord *record);
extern void route_parameter_count_at_least(RouteRecord *record, u32 threshold);
extern void route_object_draw_plain_wrapped(RouteRecord *record);
extern void collision_list_update_world(RouteMirror *mirror);

void field_npc_route_driver(RouteTask *task) {
    RouteRecord *record = task->record_24;

    if (script_actor_step(record) != 0 || record->field_01C <= lbl_80349A6C || fade_layer_object_shown(record) == 0) {
        return;
    }

    switch (task->state_19) {
    case 2:
        standing_actor_idle_loop(record);
        break;
    case 3:
        roaming_actor_machine(record);
        break;
    case 4:
        roaming_actor_machine(record);
        break;
    case 5:
        shuttle_actor_machine(record);
        break;
    case 6:
        shuttle_actor_machine(record);
        break;
    case 7:
        wandering_actor_machine(record);
        break;
    case 8:
        wandering_actor_machine(record);
        break;
    case 9: {
        s32 enabled = 0;
        s32 advance = 0; /* never set in retail: the entry scan below is unreachable */

        if (stick_input_locked == 0) {
            if (npc_route_input_blocked == 0) {
                enabled = 1;
            }
        }

        if ((enabled ? 0 : advance) != 0) {
            RouteList *list;
            u16 index;
            u32 last;

            /* Step to the next non-empty entry of the count-prefixed list, wrapping to 1. */
            list = record->controller_1C8->list_1C;
            index = record->index_170;
            last = list->count_00 - 1;
            if (index < last) {
                record->index_170 = index + 1;
            }
            goto check_entry;

            do {
                record->index_170++;

            check_entry:
                list = record->controller_1C8->list_1C;
                index = record->index_170;
                last = list->count_00 - 1;
                if (index >= last) {
                    break;
                }
            } while (((u32 *)list)[(u16)index + 1] == 0);

            if (index >= last) {
                record->index_170 = 1;
            }

            actor_record_motion_restart(record, record->index_170);
        }

        if (record != 0) {
            follower_place_beside_ship(record);
            route_object_draw_with_textures(record);
        }
        break;
    }
    case 10:
        if (record != 0) {
            controller_table_nonempty(record);
            route_parameter_count_at_least(record, 0xE);

            if (record != 0) {
                follower_place_beside_ship(record);
                route_object_draw_plain_wrapped(record);
            }
        }
        break;
    case 0xFE:
    case 0xFF:
        break;
    }

    if (record->mirror_1BC != 0) {
        record->mirror_1BC->pos_18->x = record->pos_038.x;
        record->mirror_1BC->pos_18->y = record->pos_038.y;
        record->mirror_1BC->pos_18->z = record->pos_038.z;
        *(u32 *)&record->mirror_1BC->rot_20->x = record->rot_044[0];
        *(u32 *)&record->mirror_1BC->rot_20->y = record->rot_044[1];
        *(u32 *)&record->mirror_1BC->rot_20->z = record->rot_044[2];
        collision_list_update_world(record->mirror_1BC);
    }
}
