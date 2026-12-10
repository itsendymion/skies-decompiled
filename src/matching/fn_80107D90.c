typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteMotionTable RouteMotionTable;
typedef struct RouteMotionEntry RouteMotionEntry;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteObject* route_24;
};

struct RouteMotionEntry {
    s32 timer_0;
    s32 target_4;
    s32 scale_8;
    s32 delay_C;
};

struct RouteMotionTable {
    s32 pad_0;
    s32 pad_4;
    s32 count_8;
    RouteMotionEntry entries_C[];
};

struct RouteObject {
    u8 pad_000[0xE8];
    void* counter_E8;
    u8 pad_0EC[0x94];
    s32 timer_180;
    u8 pad_184[0x8];
    f32 phase_18C;
    f32 value_190;
    u8 pad_194[0x4];
    s32 mode_198;
    u8 pad_19C[0x70];
    s32 index_20C;
    s32 delay_210;
    u8 pad_214[0x28];
    s32 state_23C;
    u8 pad_240[0xC];
    f32 saved_24C;
    u8 pad_250[0xC];
    RouteMotionTable* table_25C;
};

extern s32 actor_poll_sync_record(RouteObject* route);
extern void actor_switch_motion(s32 target, RouteObject* route, f32 phase);

s32 motion_sequence_poll_sync(RouteTask* task) {
    s32 status;

    status = actor_poll_sync_record(task->route_24);
    switch (status) {
    case 1:
        {
            RouteMotionTable* table1;
            RouteObject* route1 = task->route_24;

            if (task->state_19 != 1) {
                table1 = route1->table_25C;
                route1->index_20C = 0;
                route1->timer_180 = table1->entries_C[0].timer_0;
                actor_switch_motion(table1->entries_C[0].target_4, route1,
                            (f32)table1->entries_C[0].scale_8 / 100.0f);
                route1->saved_24C = route1->value_190;
                route1->value_190 = 0.0f;
                route1->delay_210 = table1->entries_C[0].delay_C;
            }
            route1->value_190 = route1->saved_24C;
            route1->state_23C = 3;
        }
        task->state_19 = 3;
        return 1;
    case 2:
        {
            RouteObject* route2 = task->route_24;
            RouteMotionTable* table2 = route2->table_25C;

            route2->index_20C = 0;
            route2->timer_180 = table2->entries_C[0].timer_0;
            actor_switch_motion(table2->entries_C[0].target_4, route2,
                        (f32)table2->entries_C[0].scale_8 / 100.0f);
            route2->saved_24C = route2->value_190;
            route2->value_190 = 0.0f;
            route2->delay_210 = table2->entries_C[0].delay_C;
            route2->state_23C = 4;
        }
        task->state_19 = 4;
        return 1;
    default:
        return 0;
    }
}
