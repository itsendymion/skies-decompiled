typedef signed int s32;
typedef unsigned int u32;

extern unsigned char * route_manager;

extern void *actor_find_by_id(u32 id);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void field_data_unload_base_name(void *route);
extern void arena_free_list0_clone(void *route);

void named_route_unload(s32 index)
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
