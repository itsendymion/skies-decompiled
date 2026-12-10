typedef unsigned char u8;

extern u8 uv_manager;
extern void texture_cache_release_list(void *resource, int mode);
extern void texture_slot_release(void *owner, void *allocation);
extern void texture_slot_free_allocation(void *allocation);
extern void route_task_release(void *object);

void route_task_release_models(void *object) {
    u8 *state = *(u8 **)((u8 *)object + 0x24);

    if (state != 0) {
        u8 *resource = *(u8 **)(state + 0x100);

        if (resource != 0) {
            if (*(void **)(resource + 4) != 0) {
                texture_cache_release_list(resource, 0);
            }
            *(void **)(state + 0x100) = 0;
        }
    }

    if (*(void **)(state + 0x1AC) != 0) {
        texture_slot_release(&uv_manager, *(void **)(state + 0x1AC));
        *(void **)(state + 0x1AC) = 0;
    }

    if (*(void **)(state + 0x1B0) != 0) {
        texture_slot_free_allocation(*(void **)(state + 0x1B0));
        *(void **)(state + 0x1B0) = 0;
    }

    route_task_release(object);
}
