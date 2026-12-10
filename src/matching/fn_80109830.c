extern void field_data_register(int mode, void* first, void* second, void* third);

/* Register a mode-0 lookup node (field_data_register); the node result is dropped. */
void field_data_register_mode0(void* first, void* second, void* third) {
    field_data_register(0, first, second, third);
}
