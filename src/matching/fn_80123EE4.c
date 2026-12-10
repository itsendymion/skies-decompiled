extern int save_requested;
extern int save_at_world_map;
extern void* lbl_80346EC0;
extern void* task_layer0;

void ship_field_to_battle_transition_task(void);
void* task_create_after_parent(void* arg0, void (*arg1)(void));
void* arena_allocate_tracked(int size);

typedef struct fn_80123EE4_obj {
    char pad[0x24];
    void* field_24;
} fn_80123EE4_obj;

/* Creates the route transition task (callback ship_field_to_battle_transition_task) under
   task_layer0, clears both request flags and attaches a 0x20-byte block. */
void ship_route_transition_task_create(void) {
    save_requested = 0;
    save_at_world_map = 0;
    lbl_80346EC0 = task_create_after_parent(task_layer0, ship_field_to_battle_transition_task);
    ((fn_80123EE4_obj*)lbl_80346EC0)->field_24 = arena_allocate_tracked(0x20);
}
