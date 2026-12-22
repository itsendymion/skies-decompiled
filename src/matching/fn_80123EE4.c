extern int save_requested;
extern int save_at_world_map;
extern void* ship_transition_task;
extern void* task_layer0;

void ship_field_to_battle_transition_task(void);
void* task_create_after_parent(void* arg0, void (*arg1)(void));
void* arena_allocate_tracked(int size);

typedef struct ShipRouteTransitionTaskCreateObj {
    char pad[0x24];
    void* field_24;
} ShipRouteTransitionTaskCreateObj;

/* Creates the route transition task (callback ship_field_to_battle_transition_task) under
   task_layer0, clears both request flags and attaches a 0x20-byte block. */
void ship_route_transition_task_create(void) {
    save_requested = 0;
    save_at_world_map = 0;
    ship_transition_task = task_create_after_parent(task_layer0, ship_field_to_battle_transition_task);
    ((ShipRouteTransitionTaskCreateObj*)ship_transition_task)->field_24 = arena_allocate_tracked(0x20);
}
