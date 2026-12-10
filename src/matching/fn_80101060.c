typedef signed int s32;

typedef struct RouteTask RouteTask;
typedef struct RouteBackrefTable RouteBackrefTable;

extern RouteTask* field_record_spawn_object(RouteTask* task, void* allocator, s32 selector, RouteBackrefTable* table);

/* Spawns route script `selector` into an existing task. */
RouteTask* route_script_spawn_into(RouteTask* task, s32 selector, RouteBackrefTable* table) {
    return field_record_spawn_object(task, 0, selector, table);
}
