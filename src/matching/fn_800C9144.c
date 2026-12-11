typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct RouteManagerTaskTask {
    char pad_00[0x18];
    u8 flags_18;
    u8 state_19;
} RouteManagerTaskTask;

extern unsigned char *route_manager;

extern void *actor_find_by_id(u32 id);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void field_data_unload_base_name(void *route);
extern void arena_free_list0_clone(void *route);

/* Same body as the accepted named_route_unload; retail inlines it here. */
static inline void fn_800C9144_release(s32 index)
{
    void *owner;
    void *holder;
    void *resource;

    if ((*(void ***)(route_manager + 0x24))[index] != 0) {
        owner = actor_find_by_id(0x752F);
        if (owner != 0) {
            holder = *(void **)((unsigned char *)owner + 0x1CC);
            holder = *(void **)((unsigned char *)holder + 4);
            resource = *(void **)((unsigned char *)holder + 0x20);
            texture_cache_release_list(resource, 0);
        }

        field_data_unload_base_name((*(void ***)(route_manager + 0x24))[index]);
        arena_free_list0_clone((*(void ***)(route_manager + 0x24))[index]);
        (*(void ***)(route_manager + 0x24))[index] = 0;
    }
}

static inline void fn_800C9144_release_all(void)
{
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if ((*(void ***)(route_manager + 0x24))[i] != 0) {
            fn_800C9144_release(i);
        }
    }
}

void route_manager_task(RouteManagerTaskTask *task)
{
    s32 result;

    switch (task->state_19) {
    case 0xFE:
    case 0:
        task->state_19 = 1;
    case 1:
        if (result == 0) {
            task->state_19 = 2;
        }
        break;
    case 2:
        fn_800C9144_release_all();
        task->state_19 = 0xFF;
        break;
    case 0xFF:
        task->flags_18 |= 0x40;
        break;
    }
}
