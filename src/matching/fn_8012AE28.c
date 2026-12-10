extern char *ship_status_gauge;

/* Sets the status gauge current value (+0x28), capped at 99. */
void ship_status_gauge_set_current(int arg0) {
    if (arg0 > 99) {
        arg0 = 99;
    }
    *(float *)(*(char **)(ship_status_gauge + 0x24) + 0x28) = arg0;
}
