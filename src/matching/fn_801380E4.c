extern void ship_command_record_placement(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5);

/* Record a kind-6 command entry through ship_command_record_placement (entry arg1, byte 1 =
   arg0). */
void ship_command_record_kind6(int arg0, int arg1) {
    ship_command_record_placement(arg0, arg1, 6, -1, -1, -1);
}
