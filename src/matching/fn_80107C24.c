typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteObject RouteObject;
typedef struct RouteMotionTable RouteMotionTable;
typedef struct RouteMotionEntry RouteMotionEntry;
typedef struct RouteCounter RouteCounter;

struct RouteCounter {
    s32 pad_0;
    u32 count_4;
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
    unsigned char pad_000[0xE8];
    RouteCounter* counter_E8;
    unsigned char pad_0EC[0x94];
    s32 timer_180;
    unsigned char pad_184[0x8];
    f32 phase_18C;
    f32 value_190;
    unsigned char pad_194[0x4];
    s32 mode_198;
    unsigned char pad_19C[0x70];
    s32 index_20C;
    s32 delay_210;
    unsigned char pad_214[0x38];
    f32 saved_24C;
    unsigned char pad_250[0xC];
    RouteMotionTable* table_25C;
};

extern void actor_switch_motion(s32 target, RouteObject* route, f32 phase);

/*
 * Step the route's motion sequence table (+0x25C) once per frame; returns 0
 * when the table runs out. Caller: motion_sequence_task ("motloop" handler).
 */
s32 route_motion_sequence_step(RouteObject* route) {
    s32 result;
    s32 timer;
    RouteMotionTable* table;
    RouteMotionEntry* entry;

    result = 1;
    /* timer_180 holds the current entry; delay_210 counts repeats (medium). */
    timer = route->timer_180;
    if (timer <= 0) {
        /* Restore the playback rate (+0x190) saved when the hold started. */
        route->value_190 = route->saved_24C;
        /* +0x198: set when the current motion reached its end (medium). */
        if (route->mode_198 == 1) {
            if (route->delay_210 > 0) {
                route->phase_18C = 0.0f;
                route->delay_210--;
                if (route->delay_210 == 0) {
                    table = route->table_25C;
                    route->index_20C++;
                    entry = table->entries_C;
                    if (table->count_8 > route->index_20C) {
                        entry += route->index_20C;
                        /* Start the next motion; scale_8 is a rate percentage. */
                        actor_switch_motion(entry->target_4, route, (f32)entry->scale_8 / 100.0f);
                        route->saved_24C = route->value_190;
                        if (entry->timer_0 > 0) {
                            /* Hold still for timer_0 frames first. */
                            route->value_190 = 0.0f;
                        }
                        route->timer_180 = entry->timer_0;
                        route->delay_210 = entry->delay_C;
                    } else {
                        /* Sequence exhausted: park on the last frame. */
                        result = 0;
                        route->phase_18C = (f32)route->counter_E8->count_4 - 1.0f;
                        route->value_190 = 0.0f;
                        route->saved_24C = 0.0f;
                    }
                }
            } else {
                route->mode_198 = 0;
            }
        }
    } else {
        route->timer_180 = timer - 1;
    }

    return result;
}
