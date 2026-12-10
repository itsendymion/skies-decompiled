typedef signed short s16;
typedef unsigned char u8;

extern void *ship_gauge_window_tasks[];

extern void ship_gauge_window_run(void *object);
extern void texture_cache_release_list(void *resource, int mode);
extern void texture_cache_register_list(void *resource);

void ship_gauge_window_effect_callback(void *object) {
    u8 state;
    u8 *payload;

    state = *((u8 *)object + 0x19);
    payload = *(u8 **)((u8 *)object + 0x24);

    switch (state) {
    case 0:
        if (*(void **)(payload + 0x74) != 0) {
            texture_cache_register_list(*(void **)(payload + 0x74));
        }
        *((u8 *)object + 0x19) = 1;
    case 1:
        ship_gauge_window_run(object);
        break;
    case 2:
        if (*(void **)(payload + 0x74) != 0) {
            texture_cache_release_list(*(void **)(payload + 0x74), 1);
        }
        *((u8 *)object + 0x19) = 3;
    case 3: {
        s16 slot = *(s16 *)(payload + 0x10);

        *((u8 *)object + 0x18) |= 0x40;
        ship_gauge_window_tasks[slot] = 0;
        break;
    }
    }
}
