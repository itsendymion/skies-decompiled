typedef struct ShipNameCaptionCreateTaskState {
    unsigned char pad[0x24];
    unsigned char *field_24;
} ShipNameCaptionCreateTaskState;

extern void *task_layer4;
extern ShipNameCaptionCreateTaskState *ship_name_caption;

ShipNameCaptionCreateTaskState *task_set_task(void *arg0, void (*arg1)(void *));
void *arena_allocate_tracked(int size);
void ship_name_caption_task(void *arg0);

/* Creates the name caption task (callback ship_name_caption_task) with its 8-byte
 * payload (+0 hidden, +2 side, +4 text) and starts it hidden. */
void ship_name_caption_create_task(void) {
    ship_name_caption = task_set_task(task_layer4, ship_name_caption_task);
    ship_name_caption->field_24 = arena_allocate_tracked(8);

    if (ship_name_caption != 0) {
        ship_name_caption->field_24[0] = 1;
    }
}
