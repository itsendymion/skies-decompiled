typedef unsigned int u32;

typedef struct RouteManagerCreateState {
    char pad_00[0x24];
    unsigned char *slots;
} RouteManagerCreateState;

extern void *task_layer4;
extern RouteManagerCreateState * route_manager;

RouteManagerCreateState *task_set_task(void *arg0, void (*arg1)(void *));
void *arena_allocate_tracked(int size);
void route_manager_task(void *arg0);

/* Creates the route-manager task (callback route_manager_task) and its 32-entry
 * pointer slot table at +0x24, cleared to zero. No null checks. */
void route_manager_create(void) {
    int offset;

    route_manager = task_set_task(task_layer4, route_manager_task);
    route_manager->slots = arena_allocate_tracked(0x80);

    for (offset = 0; offset < 0x80; offset += 0x20) {
        *(u32 *)(route_manager->slots + offset) = 0;
        *(u32 *)(route_manager->slots + offset + 4) = 0;
        *(u32 *)(route_manager->slots + offset + 8) = 0;
        *(u32 *)(route_manager->slots + offset + 0xC) = 0;
        *(u32 *)(route_manager->slots + offset + 0x10) = 0;
        *(u32 *)(route_manager->slots + offset + 0x14) = 0;
        *(u32 *)(route_manager->slots + offset + 0x18) = 0;
        *(u32 *)(route_manager->slots + offset + 0x1C) = 0;
    }
}
