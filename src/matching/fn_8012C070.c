typedef unsigned char u8;

typedef struct ShipFadeOverlayCreateTaskState {
    u8 pad[0x24];
    u8 *bytes;
} ShipFadeOverlayCreateTaskState;

extern void *task_layer4;
extern ShipFadeOverlayCreateTaskState *ship_fade_overlay;
extern float lbl_8034A418;

extern ShipFadeOverlayCreateTaskState *task_set_task(void *, void (*)(void *));
extern u8 *arena_allocate_tracked(int);
extern void ship_fade_overlay_task(void *);

/* Creates the fade overlay task (callback ship_fade_overlay_task) with its 0xC-byte
 * payload: +0 hidden, +1 fade state, +4 level, +8 direction. Starts hidden
 * at level 0.0. */
void ship_fade_overlay_create_task(void) {
    ship_fade_overlay = task_set_task(task_layer4, ship_fade_overlay_task);
    ship_fade_overlay->bytes = arena_allocate_tracked(0xC);

    if (ship_fade_overlay != 0) {
        /* Hidden. */
        ship_fade_overlay->bytes[0] = 1;
    }

    /* Level 0.0; this store is outside the null test (retail). */
    *(float *)(ship_fade_overlay->bytes + 4) = lbl_8034A418;
}
