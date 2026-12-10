extern char ship_diagnostic_buffer[];
extern char *ship_first_diagnostic;

extern void fn_8025CB24(char *dst, char *format, ...);

/*
 * Formats the first ship-battle diagnostic message into ship_diagnostic_buffer;
 * later calls are ignored until ship_route_owners_init clears ship_first_diagnostic.
 */
void ship_diagnostic_format(char *arg0, int arg1) {
    if (ship_first_diagnostic == 0) {
        ship_first_diagnostic = ship_diagnostic_buffer;
        fn_8025CB24(ship_diagnostic_buffer, arg0, arg1);
    }
}
