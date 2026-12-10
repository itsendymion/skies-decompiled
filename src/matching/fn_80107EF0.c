typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteGroup RouteGroup;
typedef struct RouteConfig RouteConfig;
typedef struct RouteIdList RouteIdList;
typedef struct RouteMotionTable RouteMotionTable;
typedef struct RouteMotionEntry RouteMotionEntry;
typedef struct RouteCounter RouteCounter;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteObject *route_24;
};

struct RouteMotionEntry {
    s32 timer_0;
    s32 target_4;
    s32 scale_8;
    s32 delay_C;
};

struct RouteMotionTable {
    s32 first_0;
    s32 second_4;
    s32 count_8;
    RouteMotionEntry entries_C[];
};

struct RouteConfig {
    s32 count_00;
    u8 pad_04[0x20];
    RouteMotionTable table_24;
};

struct RouteIdList {
    s32 count_0;
    u32 ids_4[];
};

struct RouteGroup {
    u8 pad_00[0x4];
    u32 entry_04;
    u8 pad_08[0x8];
    RouteConfig *config_10;
    u8 pad_14[0x8];
    RouteIdList *ids_1C;
};

struct RouteCounter {
    u8 pad_0[4];
    u32 count_4;
};

struct RouteObject {
    u8 pad_000[0xE4];
    void *field_E4;
    RouteCounter *counter_E8;
    u8 pad_0EC[0x94];
    s32 timer_180;
    u8 pad_184[0x8];
    f32 phase_18C;
    f32 value_190;
    u8 pad_194[0x34];
    RouteGroup *group_1C8;
    u8 pad_1CC[0x30];
    s16 mode_1FC;
    s16 field_1FE;
    s16 field_200;
    u8 pad_202[0xA];
    s32 index_20C;
    s32 delay_210;
    u8 pad_214[0x28];
    s32 state_23C;
    u8 pad_240[0xC];
    f32 saved_24C;
    u8 pad_250[0xC];
    RouteMotionTable *table_25C;
};

extern void object_textures_register(RouteObject *route);
extern void texcoord_clear_tree_flags(void *field);
extern void actor_switch_motion(s32 target, RouteObject *route, f32 phase);
extern void *stage_block_find_or_allocate(u32 entry_id, u32 size);
extern s32 arena_stage_block_was_allocated(void);
extern s32 motion_sequence_poll_sync(RouteTask *task);

static inline s32 count_ready(RouteIdList *ids, RouteMotionTable *table)
{
    s32 count;
    s32 limit;
    s32 target;
    u32 *entries;

    count = table->count_8;
    target = table->entries_C[0].target_4;
    limit = ids->count_0;
    entries = ids->ids_4;
    do {
        if (limit <= target || entries[target] == 0) {
            break;
        }
    } while (--count > 0);
    return count;
}

void motion_sequence_start(RouteTask *task)
{
    RouteObject *route;
    RouteGroup *group;
    RouteConfig *config;
    RouteIdList *ids;
    s32 count;
    RouteMotionTable *table;
    RouteMotionEntry *entry;
    s32 *record;
    s32 first;

    task->state_19 = 5;
    route = task->route_24;
    object_textures_register(route);
    group = route->group_1C8;
    if (group == 0) {
        return;
    }
    if (group->config_10 == 0) {
        return;
    }
    if (group->ids_1C == 0) {
        return;
    }
    config = group->config_10;
    ids = group->ids_1C;
    if (config->count_00 < 0xF) {
        return;
    }
    table = &config->table_24;
    count = table->count_8;
    if (config->count_00 != (count - 1) * 4 + 0xF) {
        return;
    }
    if (count <= 0) {
        return;
    }
    if (count_ready(ids, table) != 0) {
        return;
    }

    route->table_25C = table;
    if (table->first_0 != 0 || table->second_4 != 0) {
        texcoord_clear_tree_flags(route->field_E4);
        first = table->first_0;
        if (first != 0 && table->second_4 == 0) {
            route->mode_1FC = 0;
        } else if (first == 0 && table->second_4 != 0) {
            route->mode_1FC = 1;
        } else {
            route->mode_1FC = 2;
        }
        route->field_1FE = table->first_0;
        route->field_200 = table->second_4;
    } else {
        route->mode_1FC = -1;
    }

    table = route->table_25C;
    route->index_20C = 0;
    route->timer_180 = table->entries_C[0].timer_0;
    actor_switch_motion(table->entries_C[0].target_4, route,
                (f32)table->entries_C[0].scale_8 / 100.0f);
    route->saved_24C = route->value_190;
    route->value_190 = 0.0f;
    route->delay_210 = table->entries_C[0].delay_C;
    route->state_23C = 0;
    task->state_19 = 1;

    route = task->route_24;
    record = stage_block_find_or_allocate((u16)route->group_1C8->entry_04, 4);
    if (arena_stage_block_was_allocated() == 0) {
        if (*record == 4) {
            task->state_19 = 4;
        } else if (*record == 3) {
            table = route->table_25C;
            entry = table->entries_C;
            route->index_20C = table->count_8 - 1;
            entry = &entry[route->index_20C];
            route->timer_180 = 0;
            actor_switch_motion(entry->target_4, route, (f32)entry->scale_8 / 100.0f);
            route->phase_18C = (f32)(route->counter_E8->count_4 - 1);
            if (entry->delay_C > 0) {
                route->delay_210 = 0;
            } else {
                route->delay_210 = -1;
            }
            task->state_19 = 3;
        }
    }
    motion_sequence_poll_sync(task);
}
