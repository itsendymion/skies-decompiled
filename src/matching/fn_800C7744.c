#pragma fp_contract on

typedef unsigned char u8;

typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Grid {
    int x, y, z;
} Grid;

typedef struct Route {
    u8 pad0[0x38];
    Vec position;
    u8 pad44[0xC0];
    Vec saved;
    u8 pad110[0x5A];
    u8 column, row;
    u8 pad16C[0xF4];
    int *status;
} Route;

typedef struct Task {
    u8 pad0[0x19];
    u8 state;
    u8 pad1A[0xA];
    Route *route;
} Task;

typedef struct World {
    u8 pad0[0x38];
    Vec position;
} World;

extern World *player_actor;
extern int map_cell_offset_classify(Vec *, Grid *);
extern void route_task_release(Task *);

void map_cell_relative_object_task(Task *task)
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

    switch (task->state) {
    case 0:
    case 0xFE:
        if (*route->status != 1) {
            route->position.x -= x;
            route->position.z -= z;
            route->saved.x = route->position.x;
            route->saved.y = route->position.y;
            route->saved.z = route->position.z;
            task->state = 1;
        } else {
            task->state = 0xFF;
        }
        break;
    case 1:
        if (*route->status != 1) {
            float dx = (8400.0f + (-(2400.0f * (float)(int)(
                (8400.0f - player_actor->position.x) / 2400.0f)) - 1200.0f));
            float dz = (7200.0f + (-(2400.0f * (float)(int)(
                (7200.0f - player_actor->position.z) / 2400.0f)) - 1200.0f));

            route->position.x = route->saved.x + dx - 2400.0f * (float)grid.x;
            route->position.y = route->saved.y;
            route->position.z = route->saved.z + dz - 2400.0f * (float)grid.z;
            break;
        }
        task->state = 0xFF;
        /* Finish immediately when the status changes during active tracking. */
    case 0xFF:
        route_task_release(task);
        break;
    }
}
