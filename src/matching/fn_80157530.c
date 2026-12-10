extern void *ship_first_diagnostic;
extern char ship_diagnostic_buffer[];
extern void fn_8025CB24(char *format, ...);

void ship_diagnostic_record(int first, int second, int third) {
    if (ship_first_diagnostic == 0) {
        ship_first_diagnostic = ship_diagnostic_buffer;
        fn_8025CB24(ship_diagnostic_buffer, first, second, third);
    }
}
