typedef signed int s32;

typedef struct RouteTask RouteTask;
typedef struct RouteBackrefTable RouteBackrefTable;

extern RouteTask* field_record_spawn_object(RouteTask* task, void* allocator, s32 selector, RouteBackrefTable* table);

/* Spawns route script `selector` into a newly allocated task. */
RouteTask* route_script_spawn_new(void* allocator, s32 selector, RouteBackrefTable* table) {
    return field_record_spawn_object(0, allocator, selector, table);
}
