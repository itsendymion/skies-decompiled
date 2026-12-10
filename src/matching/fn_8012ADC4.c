extern char *ship_status_gauge;

/* Starts the status gauge animation: mode 1, phase 0. */
void ship_status_gauge_start_animation(void) {
    *(int *)(*(char **)(ship_status_gauge + 0x24) + 0x14) = 1;
    *(int *)(*(char **)(ship_status_gauge + 0x24) + 0x18) = 0;
}
