extern char *ship_status_gauge;

/* Returns the status gauge mode (ship_status_gauge record +0x14); 0 once
   ship_status_gauge_animate_bar has finished animating. */
void *ship_status_gauge_get_mode(void) {
    void *inner = *(void **)(ship_status_gauge + 0x24);
    return *(void **)((char *)inner + 0x14);
}
