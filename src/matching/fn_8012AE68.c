extern char *ship_status_gauge;

/* Sets the status gauge maximum (+0x24), capped at 99. */
void ship_status_gauge_set_maximum(int arg0) {
    if (arg0 > 99) {
        arg0 = 99;
    }
    *(float *)(*(char **)(ship_status_gauge + 0x24) + 0x24) = arg0;
}
