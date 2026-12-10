extern void ship_command_record_placement(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5);

/* Record a kind-5 command entry through ship_command_record_placement, with arg2 as byte 3. */
void ship_command_record_kind5(int arg0, int arg1, int arg2) {
    ship_command_record_placement(arg0, arg1, 5, -1, arg2, -1);
}
