#pragma fp_contract on

typedef unsigned char u8;

typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Grid {
    int x, y, z;
} Grid;

typedef struct Record {
    int count;
    int values[4];
    unsigned int flags;
} Record;
typedef struct Motion {
    u8 pad0[0x10];
    Record *setup;
    u8 pad14[8];
    Record *frames;
} Motion;
typedef struct Route {
    u8 pad0[8];
    int flags8;
    float speed, weight;
    u8 pad14[0x18];
    int flags2C;
    u8 pad30[8];
    Vec position;
    u8 pad44[0xA4];
    void *alternate;
    int frame;
    u8 padF0[0x10];
    void *resource;
    Vec saved;
    u8 pad110[0x5A];
    u8 column, row;
    u8 pad16C[0xA];
    unsigned short flags176;
    u8 pad178[0x50];
    Motion *motion;
    u8 pad1CC[0x20];
    u8 acquired;
    u8 pad1ED[0x73];
    int *status;
} Route;

typedef struct Task {
    u8 pad0[0x19];
    u8 state;
    u8 pad1A[6];
    float timer;
    Route *route;
} Task;

typedef struct World {
    u8 pad0[0x38];
    Vec position;
} World;

extern World *player_actor;
extern float view_near, fog_near, fog_far;
extern const float lbl_80349174, lbl_80349178, lbl_80349154;
extern void clip_planes_push(void), clip_planes_pop(void), deferred_reset_alpha_threshold(void);
extern void view_set_near_far(float, float), deferred_set_alpha_threshold(int);
extern void texture_cache_register_list(void *), texture_cache_release_list(void *, int);
extern void route_object_draw_plain_wrapped(Route *), route_object_draw_with_textures(Route *);
extern int map_cell_offset_classify(Vec *, Grid *);
extern void route_task_release(Task *);

void map_cell_follower_delayed(Task *task)
{
    Route *route = task->route;
    Grid grid;
    float x, z;

    grid.x = route->column;
    grid.y = 0;
    grid.z = route->row;
    x = (2400.0f * -(float)grid.x + 8400.0f) - 1200.0f;
    z = (2400.0f * -(float)grid.z + 7200.0f) - 1200.0f;

    if (player_actor) {
        map_cell_offset_classify(&player_actor->position, &grid);
    } else {
        return;
    }

    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_80349174;
    view_set_near_far(view_near, lbl_80349174);
    switch (task->state) {
    case 0:
    case 0xFE:
        if (*route->status != 1) {
            int delay;
            if (route->resource) {
                route->acquired = 1;
                texture_cache_register_list(route->resource);
            } else
                route->acquired = 0;
            route->speed = lbl_80349178;
            route->weight = lbl_80349174;
            route->flags8 = 0;
            route->flags8 = 1;
            route->flags2C = 0;
            route->flags2C = 1;
            route->position.x -= x;
            route->position.z -= z;
            route->saved.x = route->position.x;
            route->saved.y = route->position.y;
            route->saved.z = route->position.z;
            delay =
                route->motion->setup->count > 3 ? route->motion->setup->values[3] : 0;
            if (delay > 0)
                task->timer = (float)-delay;
            if (route->motion->setup->flags & 0x10)
                route->flags176 &= ~0x1000;
            else
                route->flags176 |= 0x1000;
            route->flags176 |= 0x2000;
            task->state = 1;
        } else {
            task->state = 0xFF;
            task->timer = lbl_80349154;
        }
        break;
    case 1:
        if (*route->status != 1) {
            float dx = (8400.0f +
                        (-(2400.0f * (float)(int)((8400.0f - player_actor->position.x) /
                                                  2400.0f)) -
                         1200.0f));
            float dz = (7200.0f +
                        (-(2400.0f * (float)(int)((7200.0f - player_actor->position.z) /
                                                  2400.0f)) -
                         1200.0f));

            route->position.x = route->saved.x + dx - 2400.0f * (float)grid.x;
            route->position.y = route->saved.y;
            route->position.z = route->saved.z + dz - 2400.0f * (float)grid.z;
            route->frame =
                route->motion->frames->count > 0 ? route->motion->frames->values[0] : 0;
            deferred_set_alpha_threshold(0xC0);
            if (!route->alternate)
                route_object_draw_plain_wrapped(route);
            else {
                route->frame = route->motion->frames->count > 1
                                   ? route->motion->frames->values[1]
                                   : 0;
                route_object_draw_with_textures(route);
            }
            deferred_reset_alpha_threshold();
            break;
        }
        task->state = 0xFF;
        task->timer = lbl_80349154;
        /* Finish immediately when the status changes during active tracking. */
    case 0xFF:
        if (route->resource && (int)route->acquired == 1)
            texture_cache_release_list(route->resource, 0);
        route_task_release(task);
        break;
    }
    clip_planes_pop();
}
