extern char *ship_status_gauge;

/* Requests shutdown of the ship_status_gauge gauge task: state 2, which its
 * callback ship_status_gauge_task turns into 0xFF and then the finished flag 0x40. */
void ship_status_gauge_request_shutdown(void) {
    ship_status_gauge[0x19] = 2;
}
