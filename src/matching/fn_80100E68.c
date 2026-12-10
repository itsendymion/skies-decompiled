typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteRecord RouteRecord;
typedef struct RouteOwner RouteOwner;
typedef struct RouteScript RouteScript;

struct RouteObject {
    u8 pad_000[0x1CC];
    RouteOwner *owner_1CC;
};

struct RouteTask {
    void *callback_00;
    u8 pad_04[0x20];
    RouteObject *route_24;
};

struct RouteRecord {
    u8 pad_00[4];
    u32 number_04;
    u8 pad_08[0x1C];
    s8 name_24[0x44];
};

struct RouteOwner {
    u8 pad_00[4];
    RouteRecord *records_04;
};

struct RouteScript {
    s8 name_00[0x10];
    void (*handler_10)(void);
};

extern RouteScript lbl_802E2888[];
extern void (*field_route_handler)(void);
extern void *task_layer7;
extern void *window_task_layer;
extern RouteObject *player_actor;

extern int fn_8025EF88(const s8 *left, const s8 *right);
extern RouteTask *route_actor_task_spawn(void *allocator, void *kind);
extern RouteTask *spawned_task_init_object(RouteTask *task, s32 selector, RouteRecord *record);
extern void player_stand_in_child_task(void);

/* Looks the route script handler up by name (null when absent). Written with the
 * index alone (no named cursor); retail's walker is compiler-created. */
static inline void (*find_handler(const s8 *name))(void)
{
    s32 index;

    for (index = 0; lbl_802E2888[index].name_00[0] != 0; index++) {
        if (fn_8025EF88(name, lbl_802E2888[index].name_00) == 0) {
            return lbl_802E2888[index].handler_10;
        }
    }
    return 0;
}

/* Same body as the accepted route_task_spawn_with_object, inlined four times in retail. */
static inline RouteTask *spawn_task(void *allocator, void *kind, s32 selector,
                                    RouteRecord *record)
{
    RouteTask *task;

    if ((task = route_actor_task_spawn(allocator, kind)) != 0) {
        spawned_task_init_object(task, selector, record);
    }
    return task;
}

RouteTask *field_record_spawn_object(RouteTask *task, void *allocator, s32 selector, RouteOwner *owner)
{
    RouteRecord *record = &owner->records_04[selector];
    void (*handler)(void);
    RouteTask *result;

    if (*(u32 *)record->name_24 == 0x636F6D6D) {
        return 0;
    }

    if ((handler = find_handler(record->name_24)) == 0) {
        if (record->number_04 < 10000) {
            handler = field_route_handler;
        } else if (record->number_04 >= 10000) {
            handler = player_stand_in_child_task;
        } else {
            handler = field_route_handler;
        }
    }

    if (task == 0) {
        if (allocator == 0) {
            if (fn_8025EF88((const s8 *)"kmap", record->name_24) == 0) {
                result = spawn_task(task_layer7, handler, selector, record);
            } else {
                result = spawn_task(window_task_layer, handler, selector, record);
            }
        } else {
            if (fn_8025EF88((const s8 *)"kmap", record->name_24) == 0) {
                result = spawn_task(task_layer7, handler, selector, record);
            } else {
                result = spawn_task(allocator, handler, selector, record);
            }
        }
    } else {
        spawned_task_init_object(task, selector, record);
        task->callback_00 = handler;
        result = task;
    }

    result->route_24->owner_1CC = owner;
    if (record->number_04 >= 0xC6D4 && record->number_04 <= 0xC737) {
        player_actor = result->route_24;
    }
    return result;
}
