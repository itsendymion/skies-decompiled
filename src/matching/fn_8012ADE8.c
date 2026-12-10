extern char *ship_status_gauge;

/* Sets the status gauge target (+0x2C) to value, capped at 99. */
void ship_status_gauge_set_target(int arg0) {
    if (arg0 > 99) {
        arg0 = 99;
    }
    *(float *)(*(char **)(ship_status_gauge + 0x24) + 0x2C) = arg0;
}
