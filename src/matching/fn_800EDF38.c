typedef unsigned int size_t;

typedef struct CameraOwner {
    unsigned char pad_00[0x19];
    unsigned char active_19;
    unsigned char pad_1a[0x0A];
    void *state_24;
} CameraOwner;

extern void *task_layer0;
extern CameraOwner *worldmap_screen_node;
extern void *worldmap_screen_state;
extern int worldmap_screen_model;

extern void worldmap_screen_task(void);
extern CameraOwner *task_create_after_parent(void *manager, void (*callback)(void));
extern void *arena_allocate_tracked(size_t size);
extern void *memset(void *destination, int value, size_t size);

void worldmap_screen_state_create(void) {
    worldmap_screen_node = task_create_after_parent(task_layer0, worldmap_screen_task);
    worldmap_screen_node->state_24 = arena_allocate_tracked(0xDFC);
    memset(worldmap_screen_node->state_24, 0, 0xDFC);
    worldmap_screen_node->active_19 = 0;
    worldmap_screen_state = worldmap_screen_node->state_24;
    worldmap_screen_model = 0;
}
