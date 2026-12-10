extern void ship_command_record_placement(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5);

/* Places a kind-0 entry with value/extra/last -1 through ship_command_record_placement. */
void ship_command_record_kind0(int arg0, int arg1) {
    ship_command_record_placement(arg0, arg1, 0, -1, -1, -1);
}
