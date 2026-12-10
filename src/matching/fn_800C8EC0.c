typedef signed int s32;
typedef unsigned int u32;

extern unsigned char *route_manager;

extern s32 named_file_take_if_loaded(void *route);
extern void *actor_find_by_id(u32 id);
extern void texture_cache_register_list(void *resource);

s32 named_route_load(s32 index)
{
    void **slots;
    void *route;
    void *owner;
    void *holder;
    void *resource;

    slots = *(void ***)(route_manager + 0x24);
    route = slots[index];
    if (route != 0) {
        if (named_file_take_if_loaded(route) == 1) {
            owner = actor_find_by_id(0x752F);
            if (owner != 0) {
                holder = *(void **)((unsigned char *)owner + 0x1CC);
                holder = *(void **)((unsigned char *)holder + 4);
                resource = *(void **)((unsigned char *)holder + 0x20);
                texture_cache_register_list(resource);
            }
            return index;
        }
        return -1;
    }

    return index;
}
