extern char *ship_status_gauge;

/* Sets the status HUD selector (+0x10) that picks element 0's resource
   in ship_status_gauge_draw; callers pass an int despite the pointer type. */
void ship_status_gauge_set_mode(void *arg0) {
    void *inner = *(void **)(ship_status_gauge + 0x24);
    *(void **)((char *)inner + 0x10) = arg0;
}
