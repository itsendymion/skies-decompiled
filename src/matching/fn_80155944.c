extern void* ship_camera_table_entries;
extern void ship_camera_table_entry_configure(void* state, int value);

/* Script consumer (script_op_ship_camera_table): forwards the decoded block to ship_camera_table_entry_configure.
 * `value` is really the block pointer. */
void ship_script_configure_camera_table(int value) {
    ship_camera_table_entry_configure(ship_camera_table_entries, value);
}
