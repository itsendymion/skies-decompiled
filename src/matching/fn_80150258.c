typedef unsigned int u32;
typedef struct Root { char pad_00[0x10]; char *data_10; } Root;
extern void *ship_camera_block;
extern void *ship_camera_selection;
extern Root *route_owners[2];
extern void *memset(void *destination, int value, u32 size);
extern void ship_route_reset_progress(void *object);
extern void ship_block_clear_and_tag(void *object, int index);

void ship_route_reset_frame_state(void)
{
    memset(ship_camera_block, 0, 0x1616);
    ship_route_reset_progress(ship_camera_selection);
    ship_block_clear_and_tag(route_owners[0]->data_10 + 0x9C0, 0);
    ship_block_clear_and_tag(route_owners[1]->data_10 + 0x9C0, 1);
}
